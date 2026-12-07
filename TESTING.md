# Testing MUTINY on a unit

0.2.1 was played on a Digitone mk1 for about an hour. The MIDI-track support in 0.3.0 has only run
in the host test suite and the m68k compile, not on a unit. This is the first-flash checklist: work
through it in order, and stop at the first surprise.

## Before

- Back up projects and Sounds with Transfer, and check that the files are there.
- Keep Elektron's stock OS 1.44 and Elekloader's recovery steps at hand.
- Build against core-dn1 4.1 and seq-events 0.1 (README, [Building from source](README.md#building-from-source)).
- Start in a project you do not mind losing. Write down each MIDI track's channel
  (MIDI CONFIG > CHANNELS) and connect the gear to the same output.

A failure that can be undone: press NO, reload the project, or reflash stock 1.44. A failure that
cannot: the unit does not start; use the startup menu and send stock 1.44.

## 1. The synth tracks still behave

1. On T1, TRIG PARAMETERS opens MUTINY; turning A moves through OFF, EUCL, TURI, TB3P.
2. EUCL STEP 8, HITS 3 is a tresillo; the trig keys show hits, the playhead is white.
3. YES commits a page; the track plays the stored trigs; NO restores the generator.
4. TURI at LOCK 100 repeats; tapping H gives a new line; holding H freezes a pass.
5. TB3P plays a line with slides when the sound is set up as in the README.
6. FUNC + a track key still mutes; FUNC + YES/NO are the stock temporary save/reload.

## 2. Reach the MIDI tracks

1. With the page open on T1, press MIDI: MUTINY closes and the stock switches to the MIDI tracks.
2. Press a track key: M1-M4 are selected. Press TRIG PARAMETERS: MUTINY opens on that MIDI track.
3. Alternative: hold MIDI, press track key 2, release MIDI, press TRIG PARAMETERS: the page is on M2.
4. With the page open, a plain track key moves within M1-M4 and never jumps back to T1-T4.
5. MIDI again closes the page and returns to the synth bank.

## 3. Generate on M1-M4

1. On M1, A = EUCL, transport plays: the external gear receives notes on M1's channel.
2. The trig keys show the rhythm; the playhead moves; STEP, HITS, ROT, DEGR, ACNT, FILL, RIFF all
   change what is heard and shown.
3. ACNT changes velocity only. On the gear, a higher ACNT is louder/brighter by velocity; no sound
   parameter on the Digitone changes.
4. TURI on M2: LOCK 100 repeats, lower LOCK drifts, H taps a new line, holding H freezes.
5. TB3P on M3: notes and accents arrive; SLID does not hold a note into the next step (the MIDI
   track's LEN stays its own). GATE and PTCH change the line.
6. Stop and start: the line restarts with the pattern; no stuck notes (All Sound Off is stock).

## 4. Commit and undo

1. On M1, EUCL, press YES on page 1: the first 16 steps become stored MIDI trigs.
2. Stop, select M1's TRIG page: the notes are there; the external gear plays them with the
   transport.
3. Inspect a committed step's other parameters: LEN and the lock/CC pages are unchanged from
   before the commit.
4. NO puts the previous MIDI track back and resumes the generator.
5. Edit a committed step by hand, then press NO: it refuses (nothing is overwritten).
6. Commit page 2, move to M2 and commit another line; the two tracks keep their own pages.

## 5. Save, reload, migrate

1. Set a different model and controls on T1, T2, M1 and M4. Save the project.
2. Load it again: all eight tracks come back with their model, controls and TB3P seed. TURI lines
   may rebuild slightly differently; that is documented.
3. Load a project saved with 0.2.1 (or with MUTINY 0.2.1): the four synth tracks come back; M1-M4
   start at MODEL OFF. Save it again and reload: M1-M4 are now part of the record.
4. A new project, or a project without MUTINY data: every track is MODEL OFF and the patterns are
   untouched.

## 6. All eight at once

1. Put a model on T1-T4 and M1-M4. Start the transport.
2. All eight lines run; the screen and encoder response stay smooth; no track drops out.
3. TURI evolution and HOLD work while the other seven run.
4. Switch patterns while generating: every track follows the new pattern's length and key.

## 7. Edges worth a look

- Track length 1, 16 and 64 steps; STEP 65/TRK follows it.
- A scale with no intervals in OS 1.44 (README, known limits) plays chromatically.
- STEP below HITS clamps; the HITS number shows the count that plays (issue #2).
- ACNT 0 and 100; FILL 0 and 100; RIFF 0 and 100.
- Switching models on a track keeps the other models' controls for the session.
- A page past the end of the track refuses YES.

## What to report

For each surprise: the track (T1-T4/M1-M4), the model and control values, the pattern length, what
you heard and what the screen showed. A short video or a photo of the page helps. Issues:
<https://github.com/U5h10723/mutiny/issues>.
