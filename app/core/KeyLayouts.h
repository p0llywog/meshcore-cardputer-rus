#pragma once
// Data-driven physical keyboard layouts shared by every text-entry screen.
#include "Keys.h"
#include <stddef.h>
#include <stdint.h>

struct KeyMapEntry {
  char key;                 // unshifted physical QWERTY key
  const char* lower;        // UTF-8 output
  const char* upper;        // UTF-8 output with Shift
};

struct KeyLayout {
  const char* code;         // short status-bar indicator: EN, RU, EL...
  const char* nameEn;
  const char* nameFr;
  const KeyMapEntry* map;   // nullptr: pass ASCII through unchanged
  size_t count;
};

namespace keylayouts {

uint8_t count();
const KeyLayout& at(uint8_t index);

// Bit 0 (Latin) is always enabled. The other bits select layouts in Settings.
uint8_t sanitizeMask(uint32_t mask);
uint8_t sanitizeActive(uint8_t active, uint32_t mask);
uint8_t nextActive(uint8_t active, uint32_t mask);
uint8_t stepMask(uint32_t mask, int delta);
int enabledCount(uint32_t mask);
void formatMask(uint32_t mask, char* out, size_t cap);

// Shared physical-key handling: shifted punctuation maps to its base key.
char physicalBaseKey(char key, bool& upper);

// Translates one ASCII key event to UTF-8. Unmapped printable keys keep their
// ASCII value, so digits, spaces and commands work in every layout.
bool translate(uint8_t layout, char key, char out[5]);

}  // namespace keylayouts
