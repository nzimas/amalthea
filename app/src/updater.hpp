#pragma once
// Updates over Wi-Fi. The latest release carries update.json (build, release date, the appliance
// binary's address, size and SHA-256, the root image it needs) and update.json.sig (ECDSA P-256 over
// SHA-256, by the release key; the public half is built in). The Brick reads both from
// github.com/nzimas/amalthea/releases/latest/download/, checks the signature, and offers the build
// when it is newer. Installing downloads the binary beside the running one, checks its size and
// SHA-256, and swaps it in; the appliance then restarts blank and stopped (the root supervisor runs
// the new binary, and falls back to the built-in one if it fails to start three times).
// TLS (Mbed TLS) carries it; authenticity comes from the signature, so no certificate store is needed.
#include <cstdint>
#include <memory>
#include <string>
#include <vector>
namespace amalthea {

struct UpdateInfo {
  int build = 0;
  std::string date;            // YYYY-MM-DD
  std::string url, sha256;     // the appliance binary
  uint64_t size = 0;
  std::string root;            // SHA-256 of the root image it runs on (the Brick, TG3040)
  std::string rootPro;         // the same for the Brick Pro (TG4040): "root_tg4040"; empty in manifests before it
};
struct UpdateStatus {
  enum class State { Idle, Checking, UpToDate, Available, NeedsInstaller, Downloading, Ready, Failed } state = State::Idle;
  UpdateInfo info;
  std::string failure;
  float progress = 0;          // Downloading: 0 .. 1
  uint64_t serial = 0;
};

class Updater {
public:
  // app: the binary the supervisor runs; installedRoot: the root image's SHA-256 (empty: unknown).
  Updater(std::string app, int build, std::string installedRoot, std::string manifestBase, bool brickPro = false);
  ~Updater();
  void check(const std::vector<std::string> &dns);   // asynchronous; once at a time
  void install();                                    // asynchronous, after Available
  UpdateStatus status() const;
private:
  struct Impl;
  std::unique_ptr<Impl> impl;
};

// DEVICE SETTINGS: "BUILD 77   1 DEC 2026" (this build and its release date).
std::string amaltheaBuildText();

// ---- the parts without a network (tested on the host)
namespace update {
extern const char *const PublicKey;   // PEM
constexpr const char *Base = "https://github.com/nzimas/amalthea/releases/latest/download/";
bool parseManifest(const std::string &json, UpdateInfo &);
bool verify(const std::string &message, const std::string &signature, const char *publicKeyPem = PublicKey);
std::string sha256(const std::string &);
std::string formatDate(const std::string &iso);   // "2026-12-01" -> "1 DEC 2026"
// DNS (A records over UDP): a query, and the addresses in its answer (CNAMEs followed).
std::vector<uint8_t> dnsQuery(uint16_t id, const std::string &host);
std::vector<uint32_t> dnsAnswer(const uint8_t *, size_t, uint16_t id);
// URLs and HTTP responses.
bool splitUrl(const std::string &url, std::string &host, std::string &path, int &port);
struct Response { int status = 0; std::string location; long long length = -1; bool chunked = false; size_t headerEnd = 0; };
bool parseHeaders(const std::string &, Response &);   // false until the blank line has arrived
} // namespace update
} // namespace amalthea
