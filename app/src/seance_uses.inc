// Which settings a form has no use for, found by drawing pieces and moving each setting from end to end (tests/seance_tests.cpp, "uses", does it again).
constexpr int NoGestures[] = {KfFirstWords, KfKnots, KfPopulations, KfOneChord, KfCause, KfGolden, KfFamilyTree, KfGenerations, KfCrowds};   // engines play no gestures of their own
constexpr int NoManner[] = {KfFirstWords, KfKnots, KfPopulations, KfOneChord, KfCause, KfGolden, KfFamilyTree, KfGenerations, KfCrowds};
constexpr int NoEngines[] = {KfCause};
constexpr int WrittenSounds[SeanceStudyForms - SeanceWrittenForms] = {3, 4, 4, 4, 4, 4, 4, 4, 4, 3, 4, 4, 3, 4, 1, 4, 4, 4, 4, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 3, 4, 2, 2, 2, 2, 4, 4, 3, 3, 4, 4, 4, 4};   // instruments that can be heard: its parts, four at most
// The studies, in their order: instruments that can be heard, ROOT, SCALE. (tests/seance_tests.cpp, "uses")
struct StudyUse { int sounds; bool root, scale; }; constexpr StudyUse StudyUses[] = {
  {2, 1, 0}, {2, 1, 1}, {2, 1, 0}, {2, 1, 0}, {2, 0, 0}, {0, 1, 1}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {0, 1, 0}, {2, 1, 1}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {0, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 1, 1}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 0, 0}, {2, 0, 0}, {2, 0, 0}, {2, 1, 0}, {2, 1, 0}, {2, 0, 0}, {2, 1, 1}, {2, 0, 0}, {2, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 0, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {0, 1, 0}, {2, 1, 0},
  {2, 1, 0}, {4, 0, 0}, {4, 1, 1}, {4, 1, 1}, {0, 1, 1}, {0, 1, 1}, {0, 1, 1}, {0, 1, 1}, {0, 0, 0},
  {0, 1, 1}, {0, 0, 0}, {0, 1, 1}, {0, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {0, 0, 0}, {0, 1, 0}, {0, 0, 0}, {2, 1, 0}, {2, 1, 1}, {0, 1, 0}, {2, 0, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0}, {2, 1, 0},
  {2, 1, 0}};
static_assert(sizeof StudyUses / sizeof *StudyUses == size_t(SeanceForms - SeanceStudyForms), "what each study uses");
