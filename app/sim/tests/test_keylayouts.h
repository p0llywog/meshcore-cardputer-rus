// Data-driven keyboard layouts and channel sender parsing. Included from test_drivers.cpp.
#include "../../core/KeyLayouts.h"

TEST(jcuken_layout_mapping_and_shift) {
  char out[5];
  CHECK(keylayouts::translate(0, 'G', out));
  CHECK(!strcmp(out, "G"));
  CHECK(keylayouts::translate(1, 'g', out));
  CHECK(!strcmp(out, "п"));
  CHECK(keylayouts::translate(1, 'G', out));
  CHECK(!strcmp(out, "П"));
  CHECK(keylayouts::translate(1, '~', out));
  CHECK(!strcmp(out, "Ё"));
  CHECK(keylayouts::translate(1, '{', out));
  CHECK(!strcmp(out, "Х"));
  CHECK(keylayouts::translate(1, '}', out));
  CHECK(!strcmp(out, "Ъ"));
  CHECK(keylayouts::translate(1, ':', out));
  CHECK(!strcmp(out, "Ж"));
  CHECK(keylayouts::translate(1, '"', out));
  CHECK(!strcmp(out, "Э"));
  CHECK(keylayouts::translate(1, '<', out));
  CHECK(!strcmp(out, "Б"));
  CHECK(keylayouts::translate(1, '>', out));
  CHECK(!strcmp(out, "Ю"));
  CHECK(keylayouts::translate(1, '1', out));
  CHECK(!strcmp(out, "1"));
  CHECK(keylayouts::translate(1, ' ', out));
  CHECK(!strcmp(out, " "));

  bool upper = false;
  CHECK(keylayouts::physicalBaseKey('{', upper) == '[' && upper);
  CHECK(keylayouts::physicalBaseKey('q', upper) == 'q' && !upper);
  CHECK_EQ(keylayouts::sanitizeMask(0), 1);
  CHECK_EQ(keylayouts::sanitizeMask(2), 3);
  CHECK_EQ(keylayouts::nextActive(0, 3), 1);
  CHECK_EQ(keylayouts::nextActive(1, 3), 0);
  CHECK_EQ(keylayouts::nextActive(0, 1), 0);
  CHECK_EQ(keylayouts::stepMask(1, 1), 3);
  CHECK_EQ(keylayouts::stepMask(3, 1), 1);
  CHECK_EQ(keylayouts::stepMask(1, -1), 3);
  char names[16];
  keylayouts::formatMask(3, names, sizeof(names));
  CHECK(!strcmp(names, "EN+RU"));
}

TEST(channel_sender_is_kept_and_cut_between_utf8_characters) {
  char sender[23], body[MSG_TEXT_MAX + 1];
  splitChannelText("Алексей-Александров-ABCDEFGHI: Привет", sender, sizeof(sender), body, sizeof(body));
  CHECK(!strcmp(sender, "Алексей-Але"));
  CHECK(!strcmp(body, "Привет"));
  CHECK_EQ(strlen(sender), 22);

  splitChannelText("nupam ☠️: Чокак, славяне", sender, sizeof(sender), body, sizeof(body));
  CHECK(!strcmp(sender, "nupam ☠️"));
  CHECK(!strcmp(body, "Чокак, славяне"));

  splitChannelText("message without a sender", sender, sizeof(sender), body, sizeof(body));
  CHECK(!sender[0]);
  CHECK(!strcmp(body, "message without a sender"));
}
