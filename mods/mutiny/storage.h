/* SPDX-License-Identifier: GPL-2.0-or-later */
/* MUT2 project record: controls and TB3P seed persist; the source is regenerated on load.
 * Version 2 holds all eight tracks. A version-1 record (four synth tracks) still loads and is
 * rewritten as version 2 on the next save.
 *
 * The core's project data gap is 484 bytes: 'ELKP', 8 bytes of framing a record, then a zero tag.
 * digitables' TBL1 record takes 320. Version 1 (116 bytes) fitted beside it: 116 + 8 + 320 + 8 + 8
 * = 460. Version 2's 220 bytes do not; the core silently leaves one record out of a save.
 *
 * A compact eight-track record would fit: one packed model/play byte, the active model's seven
 * controls, the source seed and TB3P's seed, 11 bytes a track, 100 bytes in all (108 with framing,
 * 436 beside digitables). It cannot also keep the two inactive models' controls, which version 2
 * does; that is the trade-off, and why the full record is the one this build writes. */
#ifndef MUTINY_STORAGE_H
#define MUTINY_STORAGE_H

#include "../../src/runtime/runtime.h"
#include <stdint.h>

#define MU_STORE_VER 2u        /* layout version inside the MUT2 record */
#define MU_STORE_VER_LEGACY 1u /* four tracks, before the MIDI tracks existed */
#define MU_STORE_TRACKS MU_RT_TRACKS
#define MU_STORE_BYTES 220u
#define MU_STORE_LEGACY_BYTES 116u

/* The core copies this buffer as 32-bit words; the wire format uses explicit byte offsets. */
struct mu_store {
    _Alignas(4) uint8_t bytes[MU_STORE_BYTES];
};

void mu_store_defaults(struct mu_store *s);
int mu_store_valid(const struct mu_store *s);
/* A bad record initializes all tracks OFF/native; valid controls are clamped. A version-1 record
 * loads its four synth tracks and leaves the MIDI tracks at their defaults. */
int mu_store_decode(struct mu_rt *rt, const uint8_t *bytes, uint32_t len);
void mu_store_load(const struct mu_store *s, struct mu_rt *rt);
void mu_store_save(struct mu_store *s, const struct mu_rt *rt);
/* Compare only persisted fields; evolution's transient source does not require a write. */
int mu_store_matches(const struct mu_store *s, const struct mu_rt *rt);

#ifdef MU_STORE_PROBE
extern uint32_t mu_store_probe_saves;
#endif
#endif
