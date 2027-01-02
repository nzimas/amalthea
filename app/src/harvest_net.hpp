#pragma once
// HARVESTER's network layer (docs/HARVESTER.md): HTTP and HTTPS GETs over the Brick's own DNS
// (no resolver on the device), byte ranges, redirects through podcast trackers, and a small JSON
// reader for the directory APIs. Nothing here is authenticated: what is fetched is only listened to.
#include <atomic>
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>
namespace amalthea::harvest {

struct Url { bool tls = true; std::string host, path; int port = 443; };
bool parseUrl(const std::string &url, Url &);
std::string urlEncode(const std::string &);            // query values and path segments
std::string xmlUnescape(const std::string &);          // &amp; &lt; &gt; &quot; &#39; &#NN;

struct HttpReply {
  int status = 0;
  long long length = -1;         // Content-Length
  long long total = -1;          // the whole resource, from Content-Range (206)
  long long titleEvery = 0;      // bytes of sound between a station's titles (icy-metaint), when asked for
  bool stopped = false;          // the sink asked to stop (not an error)
  std::string error;
};
class Http {
public:
  std::vector<uint32_t> dns;                       // IPv4 servers, host order
  const std::atomic<bool> *cancel = nullptr;
  int idleSeconds = 15;
  std::string agent;                               // the client's name; empty: HARVESTER's own
  std::string within;                              // only this host and those under it, redirects too, and only over TLS; empty: anywhere
  void setDns(const std::vector<std::string> &servers);
  // GET with extra header lines ("Range: bytes=0-"). The body goes to `sink`, which returns false to
  // stop early. Redirects are followed (up to 12). True on 200 or 206, or when the sink stopped.
  bool get(const std::string &url, const std::vector<std::string> &headers,
           const std::function<bool(const char *, size_t)> &sink, HttpReply &);
  // A whole small body (at most `limit` bytes; a longer one is cut there and still returned).
  bool text(const std::string &url, std::string &out, size_t limit, std::string &error);
  uint32_t resolve(const std::string &host, std::string &error);   // IPv4, host order; 0 on failure
private:
  std::vector<std::pair<std::string, uint32_t>> cache;
};

// ---- a loopback HTTP proxy that resolves names with the app's DNS. The Brick has no resolver of
// its own (no /etc/resolv.conf, no libnss_dns), so helper programs (yt-dlp) are pointed here:
// CONNECT host:port for HTTPS, absolute-URI requests for plain HTTP. 127.0.0.1 only.
class LoopbackProxy {
public:
  ~LoopbackProxy();
  bool start(const std::vector<uint32_t> &dns, std::string &error);   // idempotent
  void stop();
  int port() const;          // 0 when not running
  struct Shared;
private:
  std::shared_ptr<Shared> shared;
};

// ---- the clock. The Brick boots in 1970 (nothing sets its time), so certificate checks (yt-dlp's)
// fail as "not yet valid". SNTP from a time server, through the app's DNS; on Linux, as root, it sets
// the system clock and the hardware clock. True when the time was set (or `dryRun` and it was read).
bool syncClock(const std::vector<std::string> &dns, std::string &error, bool dryRun = false, double *serverTime = nullptr);

// ---- JSON (the directory APIs): a small DOM; missing members read as null.
struct Json {
  enum Type { Null, Bool, Number, String, Array, Object } type = Null;
  double number = 0; bool boolean = false; std::string string;
  std::vector<Json> items;                                   // Array
  std::vector<std::pair<std::string, Json>> members;         // Object
  const Json &operator[](const std::string &key) const;
  const Json &operator[](size_t i) const;
  size_t size() const { return type == Array ? items.size() : type == Object ? members.size() : 0; }
  std::string str() const;           // a string, or a number as text
  double num() const;                // a number, or a numeric string
};
bool parseJson(const std::string &, Json &);

// ---- RSS (podcast feeds): the audio episodes.
struct Episode { std::string title, url; double seconds = 0; long long bytes = 0; };
std::vector<Episode> parseFeed(const std::string &xml, size_t maximum = 400);
double parseDuration(const std::string &);   // "5467", "1:31:07", "04:00", "240.42"
} // namespace amalthea::harvest
