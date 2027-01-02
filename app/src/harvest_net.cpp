// HARVESTER network layer (harvest_net.hpp).
#include "harvest_net.hpp"
#include "updater.hpp"
#include "mbedtls/ctr_drbg.h"
#include "mbedtls/entropy.h"
#include "mbedtls/net_sockets.h"
#include "mbedtls/ssl.h"
#include <algorithm>
#include <arpa/inet.h>
#include <cctype>
#include <cerrno>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fcntl.h>
#include <netinet/in.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/ioctl.h>
#include <net/if.h>
#include <unistd.h>
#ifndef MSG_NOSIGNAL
#define MSG_NOSIGNAL 0   // macOS: SO_NOSIGPIPE is set on the socket instead
#endif
namespace amalthea::harvest {
namespace {
double now() { return std::chrono::duration<double>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
std::string lower(std::string s) { for (auto &c : s) c = char(std::tolower(uint8_t(c))); return s; }
// One connection's socket, shared by the plain and the TLS paths.
struct Wire {
  int fd = -1;
  const std::atomic<bool> *cancel = nullptr;
  int idle = 15;
  bool cancelled() const { return cancel && cancel->load(std::memory_order_relaxed); }
  // Waits for the socket in short steps so that a cancel is heard; -1 on cancel or silence.
  bool wait(short events) const {
    double until = now() + idle;
    for (;;) {
      if (cancelled()) return false;
      pollfd p{fd, events, 0};
      int r = poll(&p, 1, 250);
      if (r > 0) return true;
      if (r < 0 && errno != EINTR) return false;
      if (now() > until) return false;
    }
  }
  long send(const void *b, size_t n) const {
    if (!wait(POLLOUT)) return -1;
    ssize_t r = ::send(fd, b, n, MSG_NOSIGNAL);
    return r < 0 ? -1 : long(r);
  }
  long recv(void *b, size_t n) const {
    if (!wait(POLLIN)) return -1;
    ssize_t r = ::recv(fd, b, n, 0);
    return r < 0 ? -1 : long(r);
  }
};
int tlsSend(void *ctx, const unsigned char *b, size_t n) { long r = static_cast<Wire *>(ctx)->send(b, n); return r < 0 ? MBEDTLS_ERR_NET_SEND_FAILED : int(r); }
int tlsRecv(void *ctx, unsigned char *b, size_t n) { long r = static_cast<Wire *>(ctx)->recv(b, n); return r < 0 ? MBEDTLS_ERR_NET_RECV_FAILED : int(r); }

struct Head {
  int status = 0; std::string location; long long length = -1, total = -1, titleEvery = 0; bool chunked = false; size_t end = 0;
};
// False until the blank line has arrived.
bool parseHead(const std::string &h, Head &r) {
  auto end = h.find("\r\n\r\n");
  if (end == std::string::npos) return false;
  r = Head{}; r.end = end + 4;
  if ((h.rfind("HTTP/1.", 0) != 0 && h.rfind("ICY ", 0) != 0) || h.size() < 12) { r.status = -1; return true; }
  r.status = std::atoi(h.c_str() + h.find(' ') + 1);
  size_t at = h.find("\r\n") + 2;
  while (at < end) {
    auto eol = h.find("\r\n", at);
    auto line = h.substr(at, eol - at); at = eol + 2;
    auto colon = line.find(':');
    if (colon == std::string::npos) continue;
    std::string key = lower(line.substr(0, colon)), value = line.substr(colon + 1);
    while (!value.empty() && value[0] == ' ') value.erase(0, 1);
    if (key == "location") r.location = value;
    else if (key == "content-length") r.length = std::atoll(value.c_str());
    else if (key == "icy-metaint") r.titleEvery = std::max(0ll, std::atoll(value.c_str()));
    else if (key == "transfer-encoding") r.chunked = lower(value).find("chunked") != std::string::npos;
    else if (key == "content-range") { auto slash = value.find('/'); if (slash != std::string::npos && value[slash + 1] != '*') r.total = std::atoll(value.c_str() + slash + 1); }
  }
  return true;
}
} // namespace

bool parseUrl(const std::string &url, Url &u) {
  size_t at;
  if (url.rfind("https://", 0) == 0) { u.tls = true; u.port = 443; at = 8; }
  else if (url.rfind("http://", 0) == 0) { u.tls = false; u.port = 80; at = 7; }
  else return false;
  auto rest = url.substr(at);
  auto slash = rest.find_first_of("/?");
  u.host = rest.substr(0, slash);
  u.path = slash == std::string::npos ? "/" : rest.substr(slash);
  if (u.path[0] == '?') u.path = "/" + u.path;
  auto at2 = u.host.rfind('@'); if (at2 != std::string::npos) u.host = u.host.substr(at2 + 1);
  auto colon = u.host.find(':');
  if (colon != std::string::npos) { u.port = std::atoi(u.host.c_str() + colon + 1); u.host = u.host.substr(0, colon); }
  for (auto &c : u.path) if (c == ' ') c = '+';   // (a stray space would break the request line)
  return !u.host.empty() && u.port > 0 && u.port < 65536;
}
std::string urlEncode(const std::string &s) {
  static const char *hex = "0123456789ABCDEF";
  std::string out;
  for (unsigned char c : s) {
    if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') out += char(c);
    else { out += '%'; out += hex[c >> 4]; out += hex[c & 15]; }
  }
  return out;
}
std::string xmlUnescape(const std::string &s) {
  std::string out; out.reserve(s.size());
  for (size_t i = 0; i < s.size(); i++) {
    if (s[i] != '&') { out += s[i]; continue; }
    auto semi = s.find(';', i);
    if (semi == std::string::npos || semi - i > 10) { out += s[i]; continue; }
    auto name = s.substr(i + 1, semi - i - 1);
    if (name == "amp") out += '&'; else if (name == "lt") out += '<'; else if (name == "gt") out += '>';
    else if (name == "quot") out += '"'; else if (name == "apos") out += '\'';
    else if (!name.empty() && name[0] == '#') {
      long code = name.size() > 1 && (name[1] == 'x' || name[1] == 'X') ? std::strtol(name.c_str() + 2, nullptr, 16) : std::strtol(name.c_str() + 1, nullptr, 10);
      if (code < 0x80) out += char(code);
      else if (code < 0x800) { out += char(0xc0 | (code >> 6)); out += char(0x80 | (code & 63)); }
      else { out += char(0xe0 | ((code >> 12) & 15)); out += char(0x80 | ((code >> 6) & 63)); out += char(0x80 | (code & 63)); }
    } else { out += s.substr(i, semi - i + 1); }
    i = semi;
  }
  return out;
}

void Http::setDns(const std::vector<std::string> &servers) {
  dns.clear();
  for (auto &s : servers) { in_addr a{}; if (inet_pton(AF_INET, s.c_str(), &a) == 1) dns.push_back(ntohl(a.s_addr)); }
}
uint32_t Http::resolve(const std::string &host, std::string &error) {
  in_addr literal{};
  if (inet_pton(AF_INET, host.c_str(), &literal) == 1) return ntohl(literal.s_addr);
  for (auto &c : cache) if (c.first == host) return c.second;
  for (auto server : dns) {
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) continue;
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons(53); a.sin_addr.s_addr = htonl(server);
    uint16_t id = uint16_t(uint64_t(now() * 1000003) ^ uint64_t(std::rand()));
    auto q = update::dnsQuery(id, host);
    if (q.empty()) { close(s); break; }
    for (int attempt = 0; attempt < 3; attempt++) {
      if (cancel && cancel->load()) { close(s); error = "CANCELLED"; return 0; }
      sendto(s, q.data(), q.size(), 0, reinterpret_cast<sockaddr *>(&a), sizeof a);
      pollfd p{s, POLLIN, 0};
      if (poll(&p, 1, 1500) > 0) {
        uint8_t b[1500]; ssize_t n = recv(s, b, sizeof b, 0);
        auto list = n > 0 ? update::dnsAnswer(b, size_t(n), id) : std::vector<uint32_t>{};
        if (!list.empty()) { close(s); cache.push_back({host, list[0]}); if (cache.size() > 64) cache.erase(cache.begin()); return list[0]; }
      }
    }
    close(s);
  }
  error = "CANNOT FIND " + host;
  return 0;
}

bool Http::get(const std::string &start, const std::vector<std::string> &headers,
               const std::function<bool(const char *, size_t)> &sink, HttpReply &reply) {
  reply = HttpReply{};
  std::string url = start;
  for (int hop = 0; hop < 12; hop++) {
    Url u;
    if (!parseUrl(url, u)) { reply.error = "BAD ADDRESS"; return false; }
    if (!within.empty()) {
      const std::string under = "." + within;
      if (u.host != within && (u.host.size() <= under.size() || u.host.compare(u.host.size() - under.size(), under.size(), under) != 0)) { reply.error = "LED ELSEWHERE"; return false; }
      if (!u.tls) { u.tls = true; u.port = 443; }
    }
    uint32_t ip = resolve(u.host, reply.error);
    if (!ip) return false;
    Wire w; w.cancel = cancel; w.idle = idleSeconds;
    w.fd = socket(AF_INET, SOCK_STREAM, 0);
    if (w.fd < 0) { reply.error = "NO NETWORK"; return false; }
#ifdef SO_NOSIGPIPE
    { int one = 1; setsockopt(w.fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one); }
#endif
    fcntl(w.fd, F_SETFL, fcntl(w.fd, F_GETFL) | O_NONBLOCK);
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons(uint16_t(u.port)); a.sin_addr.s_addr = htonl(ip);
    int c = connect(w.fd, reinterpret_cast<sockaddr *>(&a), sizeof a);
    if (c && errno != EINPROGRESS) { close(w.fd); reply.error = "CANNOT REACH " + u.host; return false; }
    if (c) {
      Wire probe = w; probe.idle = std::min(idleSeconds, 10);
      int soError = 0; socklen_t len = sizeof soError;
      if (!probe.wait(POLLOUT) || getsockopt(w.fd, SOL_SOCKET, SO_ERROR, &soError, &len) || soError) {
        close(w.fd); reply.error = w.cancelled() ? "CANCELLED" : "CANNOT REACH " + u.host; return false;
      }
    }
    mbedtls_entropy_context entropy; mbedtls_ctr_drbg_context drbg; mbedtls_ssl_config conf; mbedtls_ssl_context ssl;
    if (u.tls) { mbedtls_entropy_init(&entropy); mbedtls_ctr_drbg_init(&drbg); mbedtls_ssl_config_init(&conf); mbedtls_ssl_init(&ssl); }
    auto finish = [&](bool ok) {
      if (u.tls) { mbedtls_ssl_close_notify(&ssl); mbedtls_ssl_free(&ssl); mbedtls_ssl_config_free(&conf); mbedtls_ctr_drbg_free(&drbg); mbedtls_entropy_free(&entropy); }
      close(w.fd); return ok;
    };
    if (u.tls) {
      const char *pers = "amalthea-harvester";
      if (mbedtls_ctr_drbg_seed(&drbg, mbedtls_entropy_func, &entropy, reinterpret_cast<const unsigned char *>(pers), std::strlen(pers)) ||
          mbedtls_ssl_config_defaults(&conf, MBEDTLS_SSL_IS_CLIENT, MBEDTLS_SSL_TRANSPORT_STREAM, MBEDTLS_SSL_PRESET_DEFAULT)) { reply.error = "TLS SETUP FAILED"; return finish(false); }
      mbedtls_ssl_conf_authmode(&conf, MBEDTLS_SSL_VERIFY_NONE);
      mbedtls_ssl_conf_rng(&conf, mbedtls_ctr_drbg_random, &drbg);
      if (mbedtls_ssl_setup(&ssl, &conf) || mbedtls_ssl_set_hostname(&ssl, u.host.c_str())) { reply.error = "TLS SETUP FAILED"; return finish(false); }
      mbedtls_ssl_set_bio(&ssl, &w, tlsSend, tlsRecv, nullptr);
      int r;
      while ((r = mbedtls_ssl_handshake(&ssl)) != 0)
        if (r != MBEDTLS_ERR_SSL_WANT_READ && r != MBEDTLS_ERR_SSL_WANT_WRITE) { reply.error = w.cancelled() ? "CANCELLED" : "TLS FAILED WITH " + u.host; return finish(false); }
    }
    auto write = [&](const std::string &s) {
      for (size_t sent = 0; sent < s.size();) {
        long r = u.tls ? mbedtls_ssl_write(&ssl, reinterpret_cast<const unsigned char *>(s.data() + sent), s.size() - sent) : w.send(s.data() + sent, s.size() - sent);
        if (u.tls && (r == MBEDTLS_ERR_SSL_WANT_WRITE || r == MBEDTLS_ERR_SSL_WANT_READ)) continue;
        if (r <= 0) return false;
        sent += size_t(r);
      }
      return true;
    };
    auto read = [&](unsigned char *b, size_t n) -> long {
      for (;;) {
        long r = u.tls ? mbedtls_ssl_read(&ssl, b, n) : w.recv(b, n);
        if (u.tls && (r == MBEDTLS_ERR_SSL_WANT_READ || r == MBEDTLS_ERR_SSL_WANT_WRITE)) continue;
        if (u.tls && r == MBEDTLS_ERR_SSL_PEER_CLOSE_NOTIFY) return 0;
        return r;
      }
    };
    std::string request = "GET " + u.path + " HTTP/1.1\r\nHost: " + u.host + ((u.tls && u.port == 443) || (!u.tls && u.port == 80) ? "" : ":" + std::to_string(u.port)) +
                          "\r\nUser-Agent: " + (agent.empty() ? "Mozilla/5.0 (X11; Linux aarch64) Amalthea-Harvester/" + std::to_string(AMALTHEA_BUILD) : agent) +
                          "\r\nAccept: */*\r\nAccept-Encoding: identity\r\nConnection: close\r\n";
    for (auto &h : headers) request += h + "\r\n";
    request += "\r\n";
    if (!write(request)) { reply.error = "REQUEST FAILED"; return finish(false); }

    std::string head; Head resp; bool haveHead = false, ok = true;
    std::string chunkBuf; long long chunkLeft = 0, received = 0; bool chunksDone = false;
    auto deliver = [&](const char *p, size_t n) -> bool {
      received += (long long)n;
      if (!sink(p, n)) { reply.stopped = true; return false; }
      return true;
    };
    auto body = [&](const char *p, size_t n) -> bool {
      if (!resp.chunked) return deliver(p, n);
      chunkBuf.append(p, n);
      while (!chunksDone) {
        if (chunkLeft > 0) {
          size_t take = size_t(std::min<long long>(chunkLeft, (long long)chunkBuf.size()));
          if (!take) break;
          if (!deliver(chunkBuf.data(), take)) return false;
          chunkBuf.erase(0, take); chunkLeft -= (long long)take;
          if (!chunkLeft) chunkLeft = -2;
          continue;
        }
        if (chunkLeft == -2) { if (chunkBuf.size() < 2) break; chunkBuf.erase(0, 2); chunkLeft = 0; continue; }
        auto eol = chunkBuf.find("\r\n");
        if (eol == std::string::npos) break;
        long long size = std::strtoll(chunkBuf.c_str(), nullptr, 16);
        chunkBuf.erase(0, eol + 2);
        if (size <= 0) chunksDone = true; else chunkLeft = size;
      }
      return true;
    };
    unsigned char b[16384];
    for (;;) {
      long r = read(b, sizeof b);
      if (r == 0) break;
      if (r < 0) {
        if (haveHead && resp.length < 0 && !resp.chunked && received > 0) break;   // closed without a length
        reply.error = w.cancelled() ? "CANCELLED" : "DOWNLOAD INTERRUPTED"; ok = false; break;
      }
      if (!haveHead) {
        head.append(reinterpret_cast<char *>(b), size_t(r));
        if (head.size() > 65536) { reply.error = "BAD ANSWER"; ok = false; break; }
        if (!parseHead(head, resp)) continue;
        haveHead = true;
        reply.status = resp.status; reply.length = resp.length; reply.total = resp.total; reply.titleEvery = resp.titleEvery;
        if (resp.status >= 300 && resp.status < 400 && !resp.location.empty()) break;
        if (resp.status != 200 && resp.status != 206) { reply.error = "SERVER ANSWERED " + std::to_string(resp.status); ok = false; break; }
        if (resp.status == 200 && resp.length >= 0) reply.total = resp.length;
        if (head.size() > resp.end && !body(head.data() + resp.end, head.size() - resp.end)) break;
      } else if (!body(reinterpret_cast<char *>(b), size_t(r))) break;
      if (resp.length >= 0 && received >= resp.length) break;
      if (resp.chunked && chunksDone) break;
    }
    finish(true);
    if (reply.stopped) return true;
    if (!ok) return false;
    if (!haveHead) { reply.error = "NO ANSWER FROM " + u.host; return false; }
    if (resp.status >= 300 && resp.status < 400 && !resp.location.empty()) {
      const auto &l = resp.location;
      if (l.rfind("//", 0) == 0) url = (u.tls ? "https:" : "http:") + l;
      else if (l.rfind("/", 0) == 0) url = (u.tls ? "https://" : "http://") + u.host + (u.port == (u.tls ? 443 : 80) ? "" : ":" + std::to_string(u.port)) + l;
      else if (l.find("://") == std::string::npos) url = (u.tls ? "https://" : "http://") + u.host + u.path.substr(0, u.path.rfind('/') + 1) + l;
      else url = l;
      continue;
    }
    if (resp.length >= 0 && received < resp.length) { reply.error = "DOWNLOAD INCOMPLETE"; return false; }
    return true;
  }
  reply.error = "TOO MANY REDIRECTS";
  return false;
}
bool Http::text(const std::string &url, std::string &out, size_t limit, std::string &error) {
  out.clear();
  HttpReply r;
  bool ok = get(url, {}, [&](const char *p, size_t n) { out.append(p, std::min(n, limit - out.size())); return out.size() < limit; }, r);
  if (!ok) error = r.error;
  return ok;
}

// ---- JSON
namespace {
struct JsonReader {
  const std::string &s; size_t i = 0; int depth = 0;
  void space() { while (i < s.size() && (s[i] == ' ' || s[i] == '\n' || s[i] == '\r' || s[i] == '\t')) i++; }
  bool literal(const char *w) { size_t n = std::strlen(w); if (s.compare(i, n, w) == 0) { i += n; return true; } return false; }
  bool string(std::string &out) {
    if (i >= s.size() || s[i] != '"') return false;
    i++;
    while (i < s.size() && s[i] != '"') {
      char c = s[i++];
      if (c != '\\') { out += c; continue; }
      if (i >= s.size()) return false;
      char e = s[i++];
      switch (e) {
      case 'n': out += '\n'; break; case 't': out += '\t'; break; case 'r': out += '\r'; break;
      case 'b': case 'f': break;
      case 'u': {
        if (i + 4 > s.size()) return false;
        unsigned code = unsigned(std::strtoul(s.substr(i, 4).c_str(), nullptr, 16)); i += 4;
        if (code >= 0xd800 && code < 0xdc00 && i + 6 <= s.size() && s[i] == '\\' && s[i + 1] == 'u') {
          unsigned low = unsigned(std::strtoul(s.substr(i + 2, 4).c_str(), nullptr, 16)); i += 6;
          code = 0x10000 + ((code - 0xd800) << 10) + (low - 0xdc00);
        }
        if (code < 0x80) out += char(code);
        else if (code < 0x800) { out += char(0xc0 | (code >> 6)); out += char(0x80 | (code & 63)); }
        else if (code < 0x10000) { out += char(0xe0 | (code >> 12)); out += char(0x80 | ((code >> 6) & 63)); out += char(0x80 | (code & 63)); }
        else { out += char(0xf0 | (code >> 18)); out += char(0x80 | ((code >> 12) & 63)); out += char(0x80 | ((code >> 6) & 63)); out += char(0x80 | (code & 63)); }
        break;
      }
      default: out += e;
      }
    }
    if (i >= s.size()) return false;
    i++;
    return true;
  }
  bool value(Json &v) {
    space();
    if (i >= s.size() || ++depth > 64) return false;
    bool ok = true;
    char c = s[i];
    if (c == '{') {
      v.type = Json::Object; i++; space();
      if (i < s.size() && s[i] == '}') i++;
      else for (;;) {
        space(); std::string key; Json member;
        if (!string(key)) { ok = false; break; }
        space(); if (i >= s.size() || s[i] != ':') { ok = false; break; } i++;
        if (!value(member)) { ok = false; break; }
        v.members.emplace_back(std::move(key), std::move(member));
        space(); if (i < s.size() && s[i] == ',') { i++; continue; }
        if (i < s.size() && s[i] == '}') { i++; break; }
        ok = false; break;
      }
    } else if (c == '[') {
      v.type = Json::Array; i++; space();
      if (i < s.size() && s[i] == ']') i++;
      else for (;;) {
        Json item;
        if (!value(item)) { ok = false; break; }
        v.items.push_back(std::move(item));
        space(); if (i < s.size() && s[i] == ',') { i++; continue; }
        if (i < s.size() && s[i] == ']') { i++; break; }
        ok = false; break;
      }
    } else if (c == '"') { v.type = Json::String; ok = string(v.string); }
    else if (literal("true")) { v.type = Json::Bool; v.boolean = true; }
    else if (literal("false")) { v.type = Json::Bool; }
    else if (literal("null")) { v.type = Json::Null; }
    else {
      char *end = nullptr; v.number = std::strtod(s.c_str() + i, &end);
      if (end == s.c_str() + i) ok = false; else { v.type = Json::Number; i = size_t(end - s.c_str()); }
    }
    depth--;
    return ok;
  }
};
const Json &nullJson() { static const Json n; return n; }
} // namespace
const Json &Json::operator[](const std::string &key) const {
  if (type == Object) for (auto &m : members) if (m.first == key) return m.second;
  return nullJson();
}
const Json &Json::operator[](size_t i) const { return type == Array && i < items.size() ? items[i] : nullJson(); }
std::string Json::str() const {
  if (type == String) return string;
  if (type == Number) { char b[32]; std::snprintf(b, sizeof b, "%.15g", number); return b; }
  if (type == Array && !items.empty()) return items[0].str();
  return {};
}
double Json::num() const { return type == Number ? number : type == String ? parseDuration(string) : 0; }
bool parseJson(const std::string &s, Json &out) { out = Json{}; JsonReader r{s}; return r.value(out); }

// ---- RSS
double parseDuration(const std::string &s) {
  double total = 0, part = 0; bool any = false, decimal = false; double scale = 0.1;
  for (char c : s) {
    if (c >= '0' && c <= '9') { any = true; if (decimal) { part += (c - '0') * scale; scale /= 10; } else part = part * 10 + (c - '0'); }
    else if (c == '.') decimal = true;
    else if (c == ':') { total = (total + part) * 60; part = 0; decimal = false; scale = 0.1; }
    else if (c == ' ' || c == '\t' || c == '\n') continue;
    else break;
  }
  return any ? total + part : 0;
}
std::vector<Episode> parseFeed(const std::string &xml, size_t maximum) {
  std::vector<Episode> out;
  auto attribute = [](const std::string &tag, const char *name) -> std::string {
    std::string key = std::string(" ") + name + "=";
    auto at = tag.find(key);
    if (at == std::string::npos) return {};
    at += key.size();
    if (at >= tag.size()) return {};
    char q = tag[at];
    if (q != '"' && q != '\'') return {};
    auto end = tag.find(q, at + 1);
    return end == std::string::npos ? std::string() : xmlUnescape(tag.substr(at + 1, end - at - 1));
  };
  auto element = [](const std::string &item, const char *name) -> std::string {
    std::string open = std::string("<") + name;
    size_t at = 0;
    for (;;) {
      at = item.find(open, at);
      if (at == std::string::npos) return {};
      char next = at + open.size() < item.size() ? item[at + open.size()] : 0;
      if (next == '>' || next == ' ') break;
      at += open.size();
    }
    auto gt = item.find('>', at);
    if (gt == std::string::npos || item[gt - 1] == '/') return {};
    auto close = item.find(std::string("</") + name, gt);
    if (close == std::string::npos) return {};
    std::string v = item.substr(gt + 1, close - gt - 1);
    if (v.rfind("<![CDATA[", 0) == 0) { auto e = v.find("]]>"); v = v.substr(9, e == std::string::npos ? std::string::npos : e - 9); return v; }
    return xmlUnescape(v);
  };
  size_t at = 0;
  while (out.size() < maximum) {
    auto start = xml.find("<item", at);
    if (start == std::string::npos) break;
    auto end = xml.find("</item>", start);
    if (end == std::string::npos) end = xml.size();
    std::string item = xml.substr(start, end - start);
    at = end;
    auto e = item.find("<enclosure");
    if (e == std::string::npos) continue;
    auto close = item.find('>', e);
    std::string tag = " " + item.substr(e + 10, close == std::string::npos ? std::string::npos : close - e - 10);
    Episode ep;
    ep.url = attribute(tag, "url");
    std::string type = lower(attribute(tag, "type"));
    ep.bytes = std::atoll(attribute(tag, "length").c_str());
    std::string path = lower(ep.url.substr(0, ep.url.find('?')));
    bool mp3 = type.find("mpeg") != std::string::npos || type.find("mp3") != std::string::npos ||
               (type.empty() && path.size() > 4 && path.compare(path.size() - 4, 4, ".mp3") == 0);
    if (ep.url.empty() || !mp3) continue;
    ep.title = element(item, "title");
    ep.seconds = parseDuration(element(item, "itunes:duration"));
    out.push_back(std::move(ep));
  }
  return out;
}
} // namespace amalthea::harvest

// ---- LoopbackProxy
#include <thread>
#include <mutex>
namespace amalthea::harvest {
struct LoopbackProxy::Shared {
  std::atomic<bool> stop{false};
  std::atomic<int> port{0}, connections{0};
  int listener = -1;
  std::vector<uint32_t> dns;
  std::thread acceptor;
};
namespace {
int dialTcp(uint32_t ip, int port, int timeoutMs) {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return -1;
#ifdef SO_NOSIGPIPE
  { int one = 1; setsockopt(fd, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one); }
#endif
  fcntl(fd, F_SETFL, fcntl(fd, F_GETFL) | O_NONBLOCK);
  sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons(uint16_t(port)); a.sin_addr.s_addr = htonl(ip);
  if (connect(fd, reinterpret_cast<sockaddr *>(&a), sizeof a) && errno != EINPROGRESS) { close(fd); return -1; }
  pollfd p{fd, POLLOUT, 0};
  int err = 0; socklen_t len = sizeof err;
  if (poll(&p, 1, timeoutMs) <= 0 || getsockopt(fd, SOL_SOCKET, SO_ERROR, &err, &len) || err) { close(fd); return -1; }
  return fd;
}
bool sendAll(int fd, const char *b, size_t n) {
  while (n) {
    ssize_t w = ::send(fd, b, n, MSG_NOSIGNAL);
    if (w < 0 && (errno == EAGAIN || errno == EINTR)) { pollfd p{fd, POLLOUT, 0}; if (poll(&p, 1, 15000) <= 0) return false; continue; }
    if (w <= 0) return false;
    b += w; n -= size_t(w);
  }
  return true;
}
void serveClient(std::shared_ptr<LoopbackProxy::Shared> sh, int client) {
  ++sh->connections;
  fcntl(client, F_SETFL, fcntl(client, F_GETFL) | O_NONBLOCK);
#ifdef SO_NOSIGPIPE
  { int one = 1; setsockopt(client, SOL_SOCKET, SO_NOSIGPIPE, &one, sizeof one); }
#endif
  std::string head;
  char buf[16384];
  int upstream = -1;
  auto finish = [&] { if (upstream >= 0) close(upstream); close(client); --sh->connections; };
  // The request head (up to the blank line).
  while (head.find("\r\n\r\n") == std::string::npos && head.size() < 65536 && !sh->stop) {
    pollfd p{client, POLLIN, 0};
    if (poll(&p, 1, 1000) <= 0) { if (p.revents) break; continue; }
    ssize_t r = recv(client, buf, sizeof buf, 0);
    if (r <= 0) break;
    head.append(buf, size_t(r));
  }
  const size_t end = head.find("\r\n\r\n");
  const size_t line = head.find("\r\n");
  if (end == std::string::npos || line == std::string::npos) { finish(); return; }
  std::string request = head.substr(0, line);
  const size_t sp1 = request.find(' '), sp2 = request.rfind(' ');
  if (sp1 == std::string::npos || sp2 <= sp1) { finish(); return; }
  const std::string method = request.substr(0, sp1), target = request.substr(sp1 + 1, sp2 - sp1 - 1), version = request.substr(sp2 + 1);
  std::string host; int port = 80; std::string forward;
  if (method == "CONNECT") {
    const size_t colon = target.rfind(':');
    host = target.substr(0, colon);
    port = colon == std::string::npos ? 443 : std::atoi(target.c_str() + colon + 1);
  } else {
    Url u;
    if (!parseUrl(target, u) || u.tls) { const char *bad = "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n"; sendAll(client, bad, std::strlen(bad)); finish(); return; }
    host = u.host; port = u.port;
    // Origin-form request line; drop the proxy's own headers; one request per connection.
    std::string rest = head.substr(line + 2), kept;
    size_t at = 0;
    while (at < rest.size()) {
      size_t eol = rest.find("\r\n", at); if (eol == std::string::npos) eol = rest.size();
      std::string h = rest.substr(at, eol - at);
      std::string lh = lower(h);
      if (!h.empty() && lh.rfind("proxy-", 0) != 0 && lh.rfind("connection:", 0) != 0) kept += h + "\r\n";
      if (h.empty()) break;
      at = eol + 2;
    }
    forward = method + " " + u.path + " " + version + "\r\nConnection: close\r\n" + kept + "\r\n" + head.substr(end + 4);
  }
  Http resolver; resolver.dns = sh->dns; resolver.cancel = &sh->stop;
  std::string error;
  const uint32_t ip = resolver.resolve(host, error);
  if (ip) upstream = dialTcp(ip, port, 10000);
  if (upstream < 0) { const char *bad = "HTTP/1.1 502 Bad Gateway\r\nContent-Length: 0\r\n\r\n"; sendAll(client, bad, std::strlen(bad)); finish(); return; }
  if (method == "CONNECT") {
    const char *ok = "HTTP/1.1 200 Connection established\r\n\r\n";
    if (!sendAll(client, ok, std::strlen(ok))) { finish(); return; }
    if (head.size() > end + 4 && !sendAll(upstream, head.data() + end + 4, head.size() - end - 4)) { finish(); return; }
  } else if (!sendAll(upstream, forward.data(), forward.size())) { finish(); return; }
  // Relay both ways until either side closes (or two idle minutes pass).
  int idle = 0;
  bool clientOpen = true, upstreamOpen = true;
  while (!sh->stop && (clientOpen || upstreamOpen) && idle < 120) {
    pollfd p[2] = {{client, short(clientOpen ? POLLIN : 0), 0}, {upstream, short(upstreamOpen ? POLLIN : 0), 0}};
    const int n = poll(p, 2, 1000);
    if (n < 0 && errno != EINTR) break;
    if (n <= 0) { ++idle; continue; }
    idle = 0;
    for (int side = 0; side < 2; ++side) {
      if (!(p[side].revents & (POLLIN | POLLHUP | POLLERR))) continue;
      const int from = side ? upstream : client, to = side ? client : upstream;
      ssize_t r = recv(from, buf, sizeof buf, 0);
      if (r < 0 && (errno == EAGAIN || errno == EINTR)) continue;
      if (r <= 0) {
        (side ? upstreamOpen : clientOpen) = false;
        shutdown(to, SHUT_WR);
        continue;
      }
      if (!sendAll(to, buf, size_t(r))) { clientOpen = upstreamOpen = false; break; }
    }
    if (!clientOpen && !upstreamOpen) break;
    if (!upstreamOpen && clientOpen) break;   // the server finished: nothing more will come
  }
  finish();
}
} // namespace

// The Brick's minimal system never raises the loopback interface; Linux gives it 127.0.0.1 as it comes up.
static void raiseLoopback() {
#ifdef __linux__
  int s = socket(AF_INET, SOCK_DGRAM, 0);
  if (s < 0) return;
  ifreq r{};
  std::snprintf(r.ifr_name, IFNAMSIZ, "lo");
  if (!ioctl(s, SIOCGIFFLAGS, &r) && !(r.ifr_flags & IFF_UP)) { r.ifr_flags |= IFF_UP; ioctl(s, SIOCSIFFLAGS, &r); }
  close(s);
#endif
}

LoopbackProxy::~LoopbackProxy() { stop(); }
int LoopbackProxy::port() const { return shared ? shared->port.load() : 0; }
bool LoopbackProxy::start(const std::vector<uint32_t> &dns, std::string &error) {
  if (shared && shared->port) { shared->dns = dns; return true; }
  raiseLoopback();
  auto sh = std::make_shared<Shared>();
  sh->dns = dns;
  sh->listener = socket(AF_INET, SOCK_STREAM, 0);
  if (sh->listener < 0) { error = "NO NETWORK"; return false; }
  int one = 1; setsockopt(sh->listener, SOL_SOCKET, SO_REUSEADDR, &one, sizeof one);
  sockaddr_in a{}; a.sin_family = AF_INET; a.sin_addr.s_addr = htonl(INADDR_LOOPBACK); a.sin_port = 0;
  socklen_t len = sizeof a;
  if (bind(sh->listener, reinterpret_cast<sockaddr *>(&a), sizeof a) || listen(sh->listener, 16) ||
      getsockname(sh->listener, reinterpret_cast<sockaddr *>(&a), &len)) { close(sh->listener); error = "NO NETWORK"; return false; }
  sh->port = ntohs(a.sin_port);
  sh->acceptor = std::thread([sh] {
    while (!sh->stop) {
      pollfd p{sh->listener, POLLIN, 0};
      if (poll(&p, 1, 500) <= 0) continue;
      int c = accept(sh->listener, nullptr, nullptr);
      if (c < 0) continue;
      std::thread(serveClient, sh, c).detach();
    }
  });
  shared = sh;
  return true;
}
void LoopbackProxy::stop() {
  if (!shared) return;
  shared->stop = true;
  if (shared->acceptor.joinable()) shared->acceptor.join();
  close(shared->listener);
  // Connection threads hold the shared state and leave within a second of `stop`.
  for (int i = 0; i < 30 && shared->connections; ++i) std::this_thread::sleep_for(std::chrono::milliseconds(100));
  shared.reset();
}
} // namespace amalthea::harvest

// ---- the clock
#include <ctime>
#include <sys/time.h>
#ifdef __linux__
#include <linux/rtc.h>
#endif
namespace amalthea::harvest {
bool syncClock(const std::vector<std::string> &dns, std::string &error, bool dryRun, double *serverTime) {
  Http resolver; resolver.setDns(dns);
  for (const char *host : {"time.google.com", "pool.ntp.org", "time.cloudflare.com"}) {
    const uint32_t ip = resolver.resolve(host, error);
    if (!ip) continue;
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) { error = "NO NETWORK"; return false; }
    sockaddr_in a{}; a.sin_family = AF_INET; a.sin_port = htons(123); a.sin_addr.s_addr = htonl(ip);
    unsigned char packet[48] = {0x23};   // version 4, client
    for (int attempt = 0; attempt < 3; ++attempt) {
      sendto(s, packet, sizeof packet, 0, reinterpret_cast<sockaddr *>(&a), sizeof a);
      pollfd p{s, POLLIN, 0};
      if (poll(&p, 1, 1500) <= 0) continue;
      unsigned char reply[48];
      if (recv(s, reply, sizeof reply, 0) < 48 || (reply[0] & 7) != 4 || !reply[1]) continue;   // a server reply, synchronised
      const uint32_t secs = uint32_t(reply[40]) << 24 | uint32_t(reply[41]) << 16 | uint32_t(reply[42]) << 8 | reply[43];
      const uint32_t frac = uint32_t(reply[44]) << 24 | uint32_t(reply[45]) << 16 | uint32_t(reply[46]) << 8 | reply[47];
      close(s);
      const double epoch = double(secs) - 2208988800.0 + double(frac) / 4294967296.0;   // NTP counts from 1900
      if (epoch < 1.7e9) { error = "BAD TIME"; return false; }
      if (serverTime) *serverTime = epoch;
      if (dryRun) return true;
      timeval tv{time_t(epoch), suseconds_t((epoch - std::floor(epoch)) * 1e6)};
      if (settimeofday(&tv, nullptr)) { error = "CANNOT SET CLOCK"; return false; }
#ifdef __linux__
      // Keep it across a restart: the hardware clock, in UTC.
      int rtc = open("/dev/rtc0", O_WRONLY);
      if (rtc >= 0) {
        time_t t = tv.tv_sec; tm u{}; gmtime_r(&t, &u);
        rtc_time r{}; r.tm_sec = u.tm_sec; r.tm_min = u.tm_min; r.tm_hour = u.tm_hour; r.tm_mday = u.tm_mday; r.tm_mon = u.tm_mon; r.tm_year = u.tm_year;
        ioctl(rtc, RTC_SET_TIME, &r);
        close(rtc);
      }
#endif
      return true;
    }
    close(s);
  }
  if (error.empty()) error = "NO TIME SERVER";
  return false;
}
} // namespace amalthea::harvest
