# RPT Advanced Linux hwmon adapter

This versioned capability provides Linux sensor reads and PWM control on
non-audio controller threads. Sensor/PWM policy and calibration stay with the
controller. The production implementation and public header come unmodified
from controller alpha36, commit `99c1867b09d128dabc4f537d0800fa6df7381622`.
See `RELEASE-SOURCE.sha256` and `RELEASE-SOURCE.git-objects`.

The independent package names, standard multiarch runtime directory and SDK
header path do not replace the bundled controller packages or private paths.
The new controller dependency and loader path are separate work.

Run `make quality` and `make platform-verify` in the quality environment.
The tests use fixture sensor-library calls and temporary files; the packaged
ABI smoke checks metadata and pre-acquisition input rejection without
accessing any real sensor or GPIO device.
