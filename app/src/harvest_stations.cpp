// HARVESTER's STATIONS (docs/HARVESTER.md): stations chosen one by one for MUSIC, and the reader
// of the titles they send inside the sound.
#include "harvest_sources.hpp"
#include <algorithm>
#include <cstring>
namespace amalthea::harvest {
namespace {
constexpr unsigned D = 1u << unsigned(Character::Drone), T = 1u << unsigned(Character::Texture),
                   N = 1u << unsigned(Character::Noise), P = 1u << unsigned(Character::Pitched);
// `passed`: the CHARACTERs its sound passed when it was tried (2026-12-29, about a minute each).
// They only tip the draw; the test decides.
const Station Table[] = {
    // ---- composed and performed
    {"RESONANCE EXTRA", "RESONANCE EXTRA", "http://stream.resonance.fm:8000/resonance-extra", 192, false, false, T},
    {"NAISA RADIO", "NAISA RADIO", "http://11771.cloudrad.io:9190/live", 192, false, false, P},
    {"WAVE FARM", "WAVE FARM STANDING WAVE", "https://audio.wavefarm.org/transmissionarts.mp3", 128, false, false, P},
    {"WAVE FARM", "WAVE FARM HERE GOES", "https://audio.wavefarm.org/heregoes.mp3", 128, false, false, D | P},
    {"RADIO TSONAMI", "RADIO TSONAMI", "https://radio-tsonami-b24c40dc.radiocult.fm/stream", 320, false, false, T},
    {"DRIFTCONDITIONS", "DRIFTCONDITIONS", "https://usa14.fastcast4u.com/proxy/wmodes?mp=/1", 128, false, false, T},
    {"THE LAKE RADIO", "THE LAKE RADIO", "http://hyades.shoutca.st:8627/stream", 192, false, false, P},
    {"ELECTRO-MUSIC", "ELECTRO-MUSIC EXPERIMENTAL", "http://electro-music.org:8506/radio5", 128, false, false, P},
    {"ELECTRO-MUSIC", "ELECTRO-MUSIC AMBIENCE", "http://electro-music.org:8502/radio3", 128, false, false, D | P},
    {"ELECTRO-MUSIC", "ELECTRO-MUSIC CHEZ MOSC", "http://electro-music.org:8510/radio7", 128, false, false, P | T},
    {"ELECTRO-MUSIC", "ELECTRO-MUSIC MK II", "http://electro-music.org:8500/radio2", 128, false, false, D | P},
    {"NOISE RADIO", "NOISE RADIO", "https://a2.asurahosting.com:7890/radio.mp3", 192, false, false, T | P},
    {"ETX.FM", "ETX.FM", "https://etx.fm/stream", 192, false, false, D | P},
    {"DARK AMBIENT RADIO", "DARK AMBIENT RADIO", "http://s3.viastreaming.net:8835/;", 192, false, false, T | P},
    {"NTS", "NTS SLOW FOCUS", "https://stream-mixtape-geo.ntslive.net/mixtape", 256, false, false, P | T},
    {"RADIO CAPRICE", "RADIO CAPRICE MUSIQUE CONCRETE", "http://213.141.131.10:8000/musiqueconcrete", 320, true, false, D | P},
    {"RADIO CAPRICE", "RADIO CAPRICE AVANT-GARDE CLASSICAL", "http://213.141.131.10:8004/classavant", 320, true, false, 0},
    {"RADIO CAPRICE", "RADIO CAPRICE DRONE", "http://79.111.119.111:8000/droneambient", 320, true, false, P},
    {"RADIO CAPRICE", "RADIO CAPRICE EXPERIMENTAL", "http://79.111.119.111:8004/experimentalmusic", 320, true, false, P | T},
    {"RADIO CAPRICE", "RADIO CAPRICE IMPROVISATION", "http://79.111.119.111:8000/avantgardejazz", 320, true, false, P | T},
    {"RADIO CAPRICE", "RADIO CAPRICE DARK AMBIENT", "http://79.120.39.202:8000/darkambient", 320, true, false, D | P},
    // ---- the world: places, animals, instruments the weather plays
    {"RADIO APOREE", "RADIO APOREE", "http://radio.aporee.org:8000/aporee", 192, false, true, T | N},
    {"NTS", "NTS FIELD RECORDINGS", "https://stream-mixtape-geo.ntslive.net/mixtape23", 256, false, true, T | N},
    {"RADIO CAPRICE", "RADIO CAPRICE FIELD RECORDING", "http://213.141.131.10:8000/fieldrecording", 320, true, true, T | N},
    {"WAVE FARM", "WAVE FARM LISTENING APIARY", "https://audio.wavefarm.org/listening-apiary.mp3", 128, false, true, T | D},
    {"WAVE FARM", "WAVE FARM POND STATION", "https://audio.wavefarm.org/pondstation.mp3", 160, false, true, P | T},
    {"WAVE FARM", "WAVE FARM SOLAR RADIO", "https://audio.wavefarm.org/solarradio.mp3", 128, false, true, T},
    {"WAVE FARM", "WAVE FARM TRAFFIC SAX", "https://audio.wavefarm.org/trafficsaxx.mp3", 128, false, true, T},
    {"WAVE FARM", "WAVE FARM WEATHER WARLOCK", "https://audio.wavefarm.org/weatherwarlock.mp3", 96, false, true, P | T},
};
constexpr const char *LocusList = "http://locus.creacast.com:9001/status-json.xsl";
constexpr int LocusAtOnce = 6;   // microphones per search, so that they do not crowd out the stations

// Titles come in UTF-8 or Latin-1, and nothing says which.
std::string utf8(const std::string &s) {
  bool good = true;
  for (size_t i = 0; i < s.size() && good;) {
    const auto c = uint8_t(s[i]);
    const int more = c < 0x80 ? 0 : (c & 0xE0) == 0xC0 ? 1 : (c & 0xF0) == 0xE0 ? 2 : (c & 0xF8) == 0xF0 ? 3 : -1;
    if (more < 0 || i + size_t(more) >= s.size()) { good = false; break; }
    for (int k = 1; k <= more; ++k) good = good && (uint8_t(s[i + size_t(k)]) & 0xC0) == 0x80;
    i += size_t(more) + 1;
  }
  if (good) return s;
  std::string out;
  for (char ch : s) { const auto c = uint8_t(ch); if (c < 0x80) out += ch; else { out += char(0xC0 | c >> 6); out += char(0x80 | (c & 63)); } }
  return out;
}
} // namespace

const std::vector<Station> &stations() {
  static const std::vector<Station> all(std::begin(Table), std::end(Table));
  return all;
}

void IcyReader::feed(const char *p, size_t n) {
  if (!interval) { audio.append(p, n); return; }
  while (n) {
    if (blockLeft) {   // inside a title block
      const size_t take = std::min(blockLeft, n);
      block.append(p, take); p += take; n -= take; blockLeft -= take;
      if (!blockLeft) takeTitle();
    } else if (sinceBlock == interval) {   // its length, in sixteens
      blockLeft = size_t(uint8_t(*p)) * 16; ++p; --n;
      sinceBlock = 0; block.clear();
    } else {
      const size_t take = std::min(interval - sinceBlock, n);
      audio.append(p, take); p += take; n -= take; sinceBlock += take;
    }
  }
}
void IcyReader::takeTitle() {
  static const char key[] = "StreamTitle='";
  const size_t a = block.find(key);
  if (a == std::string::npos) return;
  const size_t from = a + std::strlen(key);
  size_t end = block.find("';", from);
  if (end == std::string::npos) end = block.find('\0', from);
  std::string t = utf8(block.substr(from, end == std::string::npos ? end : end - from));
  while (!t.empty() && uint8_t(t.back()) <= ' ') t.pop_back();
  while (!t.empty() && uint8_t(t[0]) <= ' ') t.erase(0, 1);
  if (t.empty() || t == "-" || std::find(titles.begin(), titles.end(), t) != titles.end()) return;
  titles.push_back(t);
}

std::vector<Candidate> locusMicrophones(const std::string &json) {
  std::vector<Candidate> out;
  Json j;
  if (!parseJson(json, j)) return out;
  const Json &list = j["icestats"]["source"];
  // One microphone alone comes as an object, not a list.
  const size_t count = list.type == Json::Array ? list.size() : list.type == Json::Object ? 1 : 0;
  for (size_t i = 0; i < count; ++i) {
    const Json &m = list.type == Json::Array ? list[i] : list;
    if (m["server_type"].str() != "audio/mpeg") continue;
    Candidate c;
    c.kind = SourceKind::Station;
    c.field = true;
    c.url = c.id = m["listenurl"].str();
    c.channel = "LOCUS SONUS";
    c.title = "LOCUS SONUS " + m["server_name"].str();
    c.credit = "Locus Sonus, locusonus.org";
    c.bitrate = m["bitrate"].num();
    if (!c.url.empty()) out.push_back(c);
  }
  return out;
}

std::vector<Candidate> searchStations(const SourceContext &cx, Character character, bool field, std::string &error) {
  std::vector<Candidate> out;
  const unsigned bit = 1u << unsigned(character);
  for (auto &s : stations()) {
    if (s.field != field) continue;
    Candidate c;
    c.kind = SourceKind::Station;
    c.url = c.id = s.url;
    c.title = s.title;
    c.channel = s.name;
    c.bitrate = s.kbps;
    c.aac = s.aac;
    c.field = field;
    c.lean = s.passed & bit ? 1 : 0;
    out.push_back(c);
  }
  if (!field) return out;
  // The open microphones that are on now. Without the list, the stations alone.
  std::string text;
  const std::string agent = cx.http->agent;
  cx.http->agent = StationAgent;
  const bool ok = cx.http->text(LocusList, text, 1 << 20, error);
  cx.http->agent = agent;
  if (!ok) return out;
  auto microphones = locusMicrophones(text);
  for (int k = 0; k < LocusAtOnce && !microphones.empty(); ++k) {
    const size_t i = size_t(cx.rng->below(int(microphones.size())));
    Candidate c = microphones[i];
    microphones.erase(microphones.begin() + long(i));
    c.lean = (T | N) & bit ? 1 : 0;
    out.push_back(c);
  }
  return out;
}
} // namespace amalthea::harvest
