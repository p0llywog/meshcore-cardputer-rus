#include "KeyLayouts.h"
#include <stdio.h>
#include <string.h>

namespace {

const KeyMapEntry RUSSIAN[] = {
  {'`', "ё", "Ё"},
  {'q', "й", "Й"}, {'w', "ц", "Ц"}, {'e', "у", "У"}, {'r', "к", "К"}, {'t', "е", "Е"},
  {'y', "н", "Н"}, {'u', "г", "Г"}, {'i', "ш", "Ш"}, {'o', "щ", "Щ"}, {'p', "з", "З"},
  {'[', "х", "Х"}, {']', "ъ", "Ъ"},
  {'a', "ф", "Ф"}, {'s', "ы", "Ы"}, {'d', "в", "В"}, {'f', "а", "А"}, {'g', "п", "П"},
  {'h', "р", "Р"}, {'j', "о", "О"}, {'k', "л", "Л"}, {'l', "д", "Д"}, {';', "ж", "Ж"},
  {'\'', "э", "Э"},
  {'z', "я", "Я"}, {'x', "ч", "Ч"}, {'c', "с", "С"}, {'v', "м", "М"}, {'b', "и", "И"},
  {'n', "т", "Т"}, {'m', "ь", "Ь"}, {',', "б", "Б"}, {'.', "ю", "Ю"},
};

const KeyLayout LAYOUTS[] = {
  {"EN", "Latin", "Latin", nullptr, 0},
  {"RU", "Russian (JCUKEN)", "Russe (JCUKEN)", RUSSIAN, sizeof(RUSSIAN) / sizeof(RUSSIAN[0])},
};

}  // namespace

namespace keylayouts {

uint8_t count() { return sizeof(LAYOUTS) / sizeof(LAYOUTS[0]); }

const KeyLayout& at(uint8_t index) { return LAYOUTS[index < count() ? index : 0]; }

uint8_t sanitizeMask(uint32_t mask) {
  const uint32_t available = count() >= 8 ? 0xFFu : ((1u << count()) - 1u);
  mask &= available;
  return (uint8_t)((mask | 1u) & available);
}

uint8_t sanitizeActive(uint8_t active, uint32_t mask) {
  const uint8_t enabled = sanitizeMask(mask);
  return active < count() && (enabled & (1u << active)) ? active : 0;
}

uint8_t nextActive(uint8_t active, uint32_t mask) {
  const uint8_t enabled = sanitizeMask(mask);
  active = sanitizeActive(active, enabled);
  for (uint8_t step = 1; step < count(); step++) {
    const uint8_t candidate = (active + step) % count();
    if (enabled & (1u << candidate)) return candidate;
  }
  return active;
}

uint8_t stepMask(uint32_t mask, int delta) {
  const uint8_t choices = count() - 1;
  const uint32_t combinations = 1u << choices;
  uint32_t selected = sanitizeMask(mask) >> 1;
  selected = (selected + combinations + (uint32_t)delta) % combinations;
  return (uint8_t)((selected << 1) | 1u);
}

int enabledCount(uint32_t mask) {
  uint8_t enabled = sanitizeMask(mask);
  int n = 0;
  for (uint8_t i = 0; i < count(); i++) if (enabled & (1u << i)) n++;
  return n;
}

void formatMask(uint32_t mask, char* out, size_t cap) {
  if (!cap) return;
  out[0] = 0;
  const uint8_t enabled = sanitizeMask(mask);
  size_t used = 0;
  for (uint8_t i = 0; i < count(); i++) {
    if (!(enabled & (1u << i))) continue;
    const int written = snprintf(out + used, cap - used, "%s%s", used ? "+" : "", at(i).code);
    if (written < 0 || (size_t)written >= cap - used) break;
    used += (size_t)written;
  }
}

char physicalBaseKey(char key, bool& upper) {
  upper = (key >= 'A' && key <= 'Z') || key == '~' || key == '{' || key == '}' || key == ':' ||
          key == '"' || key == '<' || key == '>';
  if (key >= 'A' && key <= 'Z') return (char)(key + 32);
  switch (key) {
    case '~': return '`';
    case '{': return '[';
    case '}': return ']';
    case ':': return ';';
    case '"': return '\'';
    case '<': return ',';
    case '>': return '.';
    default: return key;
  }
}

bool translate(uint8_t layout, char key, char out[5]) {
  out[0] = 0;
  if (key < 0x20 || key >= 0x7F) return false;
  const KeyLayout& selected = at(layout);
  if (selected.map) {
    bool upper = false;
    const char base = physicalBaseKey(key, upper);
    for (size_t i = 0; i < selected.count; i++) {
      if (selected.map[i].key == base) {
        const char* text = upper ? selected.map[i].upper : selected.map[i].lower;
        const size_t n = strlen(text);
        if (n > 4) return false;
        memcpy(out, text, n + 1);
        return true;
      }
    }
  }
  out[0] = key;
  out[1] = 0;
  return true;
}

}  // namespace keylayouts
