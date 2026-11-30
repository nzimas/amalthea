// Masters a STUDIO take from the command line: studio_master mix.wav master.wav [target 0|1|2]
#include "studio_master.hpp"
#include <chrono>
#include <cstdio>
#include <cstdlib>
using namespace amalthea;
int main(int argc, char **argv) {
  if (argc < 3) { fprintf(stderr, "usage: studio_master mix.wav master.wav [0 auto|1 streaming|2 loud]\n"); return 2; }
  auto t0 = std::chrono::steady_clock::now();
  StudioProfile pr; std::string err;
  if (!analyseTake(argv[1], pr, nullptr, nullptr, err)) { fprintf(stderr, "profile: %s\n", err.c_str()); return 1; }
  MasterPlan plan; plan.target = argc > 3 ? atoi(argv[3]) : 0; proposeMaster(pr, plan);
  auto t1 = std::chrono::steady_clock::now();
  MasterReport rep;
  if (!renderMaster(argv[1], argv[2], std::string(argv[2]) + ".work", plan, rep, nullptr, nullptr, err)) { fprintf(stderr, "master: %s\n", err.c_str()); return 1; }
  auto t2 = std::chrono::steady_clock::now();
  StudioProfile after; analyseTake(argv[2], after, nullptr, nullptr, err);
  printf("%s", masterText(plan, rep).c_str());
  printf("check: input %.1f LUFS %.1f dBTP -> master %.1f LUFS %.1f dBTP (independent measure), PLR %.1f\n", pr.integrated, pr.truePeak, after.integrated, after.truePeak, after.plr);
  fprintf(stderr, "profile %.2f s, master %.2f s\n", std::chrono::duration<double>(t1 - t0).count(), std::chrono::duration<double>(t2 - t1).count());
}
