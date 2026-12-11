# Experimental spatial concert audio

This is an **engine extension proposal**, separate from the Phase 1 `team05` branch. It changes shared SDK/engine files and adds miniaudio. It requires staff approval before use in a graded submission. The existing boundary rule is deliberately unchanged; a normal student PR containing these engine changes is not eligible for that gate.

## Quick launch

If your recordings are already in the directory below, run:

```sh
python3 tools/citylab.py run team05 --audio --time 21
```

The `--audio` helper flag enables `CITYLAB_AUDIO` in the normal build, rebuilds it and starts you on foot four metres inside the gate. Explicit camera/view options are preserved. `--audio --no-build` rejects an audio-disabled build instead of silently running it. The default CMake configuration is still OFF for compatibility; the ordinary orbit preview is usually outside the plot and therefore silent. Pressing U can mute the playlist; J/K change its volume.

The console reports the actual output backend/device, number of loaded recordings, first playing track, missing files, a disabled build or a listener outside the plot. A null device is treated as unavailable instead of pretending to have speaker output. The concert reference distance is 25 m so music remains audible at the entrance and grows louder nearer the stage.

## Run with your recordings

From the repository root on `feature/spatial-concert-audio`:

```sh
cmake -S . -B build-audio-on -DCMAKE_BUILD_TYPE=Release -DCITYLAB_TEAMS=team05 -DCITYLAB_AUDIO=ON
cmake --build build-audio-on --config Release --parallel 2
mkdir -p local-audio/team05
```

Put your locally obtained recordings in this directory, with exactly these names:

```
local-audio/team05/01-the-fate-of-ophelia.mp3
local-audio/team05/02-opalite.mp3
local-audio/team05/03-look-what-you-made-me-do.mp3
```

Then run:

```sh
./build-audio-on/citylab --team team05 --walk --time 21
```

On Windows, run `build-audio-on\Release\citylab.exe` instead. Use Explorer to create the directory and copy recordings. On macOS/Linux the command above applies. Only Linux builds have been verified locally; the audio CI workflow also targets Windows and macOS.

Walk through the gate: the playlist fades in. Approach the main stage for greater volume. Turn to hear the stage move between your left and right speakers/headphones. Exit to fade out and pause, preserving the decoder position for re-entry. Tracks advance in the specified order and loop. Missing/corrupt tracks are skipped; if all are missing, the venue runs silently and logs a message. **No Taylor Swift recordings are distributed or downloaded by this feature.** Merely enabling the build does not supply the songs.

- **U:** enable/disable music (fades to silence; resumes when enabled inside the plot).
- **J / K:** decrease/increase maximum volume in steps of 0.1 (0..1).
- **`--no-audio`:** disable all audio for that run, without opening a device.
- **`-DCITYLAB_AUDIO=OFF`:** compile without the backend (the default).

The ignored root `local-audio/` directory is outside every team folder. It is not visited by lint or the official team ZIP packer. Do not copy recordings into `teams/`, `core/` or Git. A submission ZIP alone does not contain this engine extension; it is not an audio-capable standalone distribution.

## Design

`Context::createAudioPlaylist` accepts at most three bare filenames in the caller's own local audio directory, only during init, and returns at most one handle per zone. Canonical filename checks reject parent traversal and symlink escapes. Old/custom Context implementations inherit an empty default implementation. The host owns the playlist, updates it even when the zone loses focus, and stops it on failure, restart and destruction.

The host supplies `Frame.cameraForward` transformed through the plot's inverse rotation. Stereo panning is based on `dot(normalize(source-eye), normalize(forward x up))`. This is horizontal stereo direction with smooth gain, not HRTF, occlusion, reverb, or surround rendering. Gain is `volume / (1 + distance/referenceDistance)` while the camera's x/z coordinates are inside the plot. A first-order envelope uses `1-exp(-dt/fadeSeconds)` for both gain and pan. The default stage source is (0,2,-35), scaled along the plot depth.

`SpatialPlaylist` contains the policy; `PlaylistTransport` isolates device operations. The miniaudio implementation streams decoded MP3/WAV/FLAC audio, shares one lazily opened device across plots, and allows one active track per playlist. The outgoing track stops before the next starts. Disabling/exit fades end in pause, not rewind. Completed tracks rewind for the next playlist cycle. Stereo recordings are panned as a stereo signal; a mono recording gives a more localized point source.

The backend is miniaudio **0.11.21**, vendored from https://github.com/mackron/miniaudio/tree/0.11.21. Its original dual MIT/public-domain licence is preserved in `core/external/miniaudio/LICENSE`. The included implementation is unchanged; `implementation.cpp` enables it in one translation unit. Audio workers belong to the engine dependency; team code still creates no threads or subprocesses. No additional system development packages are needed for desktop audio.

## Validation

Build/test both configurations:

```sh
cmake -S . -B build-audio-off -DCITYLAB_TEAMS=team05 -DCITYLAB_AUDIO=OFF -DCITYLAB_AUDIO_TESTS=ON -DCITYLAB_WERROR=ON
cmake --build build-audio-off --parallel 2
ctest --test-dir build-audio-off --output-on-failure
cmake -S . -B build-audio-on -DCITYLAB_TEAMS=team05 -DCITYLAB_AUDIO=ON -DCITYLAB_AUDIO_TESTS=ON -DCITYLAB_WERROR=ON
cmake --build build-audio-on --parallel 2
ctest --test-dir build-audio-on --output-on-failure
```

The policy test covers entry, exit, distance, turning, track order, looping, pause/resume, mute, invalid listener values and cleanup with an instrumented transport. The backend test writes temporary synthetic WAV tones, decodes them using the actual streaming backend and renders offline stereo PCM. It verifies left/right channel energy, silence after pause, decoder EOF progression and missing/corrupt files. It does not need speakers or copyrighted assets. Those temporary fixtures are removed after the test. This is measured decoder output, not a claim that the requested songs have been auditioned.

The graphical checker always disables audio to keep grading deterministic and avoid opening sound devices in CI. Audio should additionally be checked manually with your own recordings, headphones and normal real-time camera movement. Missing devices/unsupported recordings must not prevent rendering.

### Local results for this proposal

- Linux Release builds with `CITYLAB_AUDIO=ON` and `OFF`, both with `CITYLAB_WERROR=ON`: pass.
- CTest, OFF: 1/1 policy test passed; ON: 2/2 policy and decoded-stereo tests passed.
- Team05 lint: no errors (existing missing-member warning).
- Audio-enabled graphical checker: PASS, 0 failures, existing registration warning, 77,772 vertices, 4.39 ms average draw time. Checker mode suppresses devices as designed.
- Real Taylor Swift recordings and physical speaker output have not been auditioned; no recordings were supplied. Windows/macOS builds are delegated to CI and are not claimed as locally tested.


### Silence regression fix

The normal `build/` cache was OFF while the separate `build-audio-on/` cache was ON, and the default orbit preview places the listener outside the plot. The quick launch above fixes both conditions without expanding the audible region beyond the plot. Helper tests cover enabling/rebuilding, entering the plot, preserving explicit camera selection, and rejecting a disabled `--no-build` launch. All supplied local MP3s can be checked without speaker output using:

```sh
./build-audio-on/citylab_audio_backend_tests local-audio/team05/01-the-fate-of-ophelia.mp3 local-audio/team05/02-opalite.mp3 local-audio/team05/03-look-what-you-made-me-do.mp3
```

This decodes the first two seconds to memory and reports signal energy, without writing or uploading recordings.

The silence fix was verified locally using the three supplied MP3s: each decoded nonzero stereo PCM. The quick-launch command configured the normal `build/` with audio ON, loaded all three tracks through PulseAudio, placed the listener inside the plot and logged playback of the first track. This confirms decoding and application playback state, not a subjective listening check. No recording bytes were copied into Git or the submission folder.
