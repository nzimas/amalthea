# Mutable Instruments Braids oscillators

Emilie Gillet's Braids, from <https://github.com/pichenettes/eurorack> commit
`f4cfa7697095a28d292bff758beb51deb49b5a86`: the macro oscillator and what it needs (`analog_oscillator`,
`digital_oscillator`, `macro_oscillator`, `excitation.h`, `svf.h`, `parameter_interpolation.h`, `settings.h` for the list
of models, `resources`), every file unchanged. MIT licence; the full notice is in each source file's header.

They build against the stmlib in `third_party/clouds/stmlib` (its only difference from upstream: a thread-local random
generator state, so rows rendered on different threads never share one).

Used by MEKANOS, DRUMATIC's sixth engine (`src/mekanos_osc.cpp`, docs/DRUMATIC.md).

The module's hardware layer (`braids.cc`, `ui`, `settings.cc`, `quantizer`, drivers) is not included.
"Mutable Instruments" and "Braids" are Mutable Instruments' names; they are given here as the source of the code only.
