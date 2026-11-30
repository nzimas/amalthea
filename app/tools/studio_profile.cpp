// Profiles a STUDIO take from the command line: studio_profile TAKE/mix.wav
#include "studio_profile.hpp"
#include <chrono>
#include <cstdio>
using namespace amalthea;
int main(int argc, char **argv) {
  if (argc < 2) { fprintf(stderr, "usage: studio_profile mix.wav\n"); return 2; }
  StudioProfile p; std::string err; auto t0 = std::chrono::steady_clock::now();
  if (!analyseTake(argv[1], p, nullptr, nullptr, err)) { fprintf(stderr, "%s\n", err.c_str()); return 1; }
  double s = std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count();
  printf("%s", profileText(p).c_str());
  fprintf(stderr, "analysed %.1f s of audio in %.2f s\n", p.seconds, s);
  return 0;
}
