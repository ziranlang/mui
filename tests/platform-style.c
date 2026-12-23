/* Checks what each platform changes, whichever style file an app loads first. */
#include "../../../src/ui/css/css.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

void css_font_family(Style *style, const char *value) {
  (void)value;
  style->font = 1;
  style->flags |= STYLE_FONT;
}

typedef struct {
  const char *tag, *classes, *attribute, *value, *within;
} Sample;

static const Sample samples[] = {
    {"button", "", 0, 0, 0},
    {"button", "", "aria-pressed", "true", 0},
    {"button", "mui-filled", 0, 0, 0},
    {"button", "mui-filled mui-error", 0, 0, 0},
    {"button", "mui-outlined", 0, 0, 0},
    {"button", "mui-text", 0, 0, 0},
    {"button", "mui-tonal", 0, 0, 0},
    {"button", "mui-small", 0, 0, 0},
    {"button", "mui-icon-button", 0, 0, 0},
    {"button", "mui-tab", "aria-selected", "false", 0},
    {"button", "mui-tab", "aria-selected", "true", 0},
    {"button", "mui-nav-tab", "aria-selected", "true", 0},
    {"button", "mui-menu-item", 0, 0, 0},
    {"button", "mui-menu-item", "aria-checked", "true", 0},
    {"button", "mui-switch", "aria-checked", "true", 0},
    {"button", "mui-accordion-summary", 0, 0, 0},
    {"button", "mui-base-button", 0, 0, 0},
    {"button", "mui-fab", 0, 0, 0},
    {"button", "mui-toggle-button", "aria-pressed", "true", 0},
    {"button", "mui-field-toggle", 0, 0, "mui-field"},
    {"a", "mui-text", 0, 0, 0},
    {"input", "", "type", "text", 0},
    {"input", "", "type", "text", "mui-field"},
    {"input", "", "type", "text", "mui-input-root"},
    {"input", "", "type", "checkbox", 0},
    {"input", "", "type", "radio", 0},
    {"input", "", "type", "range", 0},
    {"textarea", "", 0, 0, 0},
    {"select", "", 0, 0, 0},
    {"label", "mui-form-label", 0, 0, 0},
    {"div", "mui-card", 0, 0, 0},
    {"div", "mui-linear-progress", 0, 0, 0},
    {"progress", "", 0, 0, 0},
};
static const unsigned states[] = {CSS_ENABLED, CSS_ENABLED | CSS_HOVER,
                                  CSS_ENABLED | CSS_FOCUS | CSS_FOCUS_VISIBLE,
                                  CSS_ENABLED | CSS_CHECKED, CSS_DISABLED};
static const char *themes[] = {"mui mui-light", "mui mui-light mui-platform-gtk",
                               "mui mui-light mui-platform-gtk mui-own-primary",
                               "mui mui-light mui-platform-android",
                               "mui mui-light mui-platform-browser"};

enum {
  SAMPLES = sizeof samples / sizeof *samples,
  STATES = sizeof states / sizeof *states,
  THEMES = sizeof themes / sizeof *themes,
  FIELDS = 20
};

typedef struct {
  unsigned long field[FIELDS];
} Look;

static Style compute(const char *theme, const Sample *sample, unsigned state) {
  Style root_style = {0}, outer_style = {0}, style = {0};
  CssNode root = {.tag = "main", .classes = theme};
  css_compute(&root, &root_style);
  root.computed = &root_style;
  CssNode outer = {.tag = "div", .classes = sample->within, .parent = &root};
  css_compute(&outer, &outer_style);
  outer.computed = &outer_style;
  CssAttribute attribute = {sample->attribute, sample->value};
  CssNode node = {.tag = sample->tag,
                  .classes = sample->classes,
                  .parent = sample->within ? &outer : &root,
                  .attributes = &attribute,
                  .attribute_count = sample->attribute != 0,
                  .state = state};
  css_compute(&node, &style);
  return style;
}

static Look look(const char *theme, const Sample *sample, unsigned state) {
  Style s = compute(theme, sample, state);
  return (Look){{s.native_appearance,
                 s.min_width,
                 s.min_height,
                 s.max_width,
                 s.width,
                 s.height,
                 s.padding[0],
                 s.padding[1],
                 s.padding[2],
                 s.padding[3],
                 s.border,
                 s.border_color,
                 s.radius,
                 s.bg,
                 s.color,
                 s.accent,
                 s.outline,
                 s.text_transform,
                 s.shadows.count,
                 s.cursor}};
}

static void load(char **files, int count, int last) {
  css_reset();
  for (int i = 0; i < count; i++) {
    if (i != last) {
      css_add_file(files[i]);
    }
  }
  css_add_file(files[last]);
  css_add_text("[class*=\"mui-platform\"]{--mui-platform-button-height:33px;"
               "--mui-platform-button-padding:5px 11px;"
               "--mui-platform-field-height:35px;"
               "--mui-platform-field-padding:6px 13px;"
               "--mui-platform-switch-width:50px;--mui-platform-switch-height:26px;"
               "--mui-surface-text:#111213;--mui-text-disabled:#717273}");
}

static Style style_of(int theme, const char *tag, const char *classes, unsigned state) {
  Sample sample = {tag, classes, 0, 0, 0};
  return compute(themes[theme], &sample, state);
}

static void check_looks(void) {
  Style button = style_of(1, "button", "", CSS_ENABLED);
  assert(button.native_appearance == STYLE_NATIVE_AUTO && button.min_width == 0);
  assert(button.min_height == 33 && button.padding[0] == 5 && button.padding[1] == 11);
  assert(button.color == 0x111213);
  assert(style_of(1, "button", "", CSS_DISABLED).color == 0x717273);
  assert(style_of(1, "button", "mui-filled", CSS_ENABLED).native_appearance ==
         STYLE_NATIVE_PRIMARY);
  assert(style_of(2, "button", "mui-filled", CSS_ENABLED).native_appearance ==
         STYLE_NATIVE_NONE);
  assert(style_of(1, "button", "mui-text", CSS_ENABLED).native_appearance ==
         STYLE_NATIVE_FLAT);
  assert(style_of(1, "button", "mui-filled mui-error", CSS_ENABLED).native_appearance ==
         STYLE_NATIVE_DANGER);
  const char *drawn[] = {"mui-tab", "mui-nav-tab", "mui-menu-item"};
  for (int i = 0; i < 3; i++) {
    Style style = style_of(1, "button", drawn[i], CSS_ENABLED);
    assert(style.native_appearance == STYLE_NATIVE_NONE && style.min_width == 0);
  }
  /* The theme draws the switch at its own size, but not in an app's own color. */
  Style theirs = style_of(1, "button", "mui-switch", CSS_ENABLED);
  Style own = style_of(2, "button", "mui-switch", CSS_ENABLED);
  assert(theirs.native_appearance == STYLE_NATIVE_SWITCH && theirs.width == 50);
  assert(theirs.min_width == 50 && theirs.height == 26);
  assert(own.native_appearance == STYLE_NATIVE_NONE && own.width == 40);
  assert(style_of(1, "progress", "", CSS_ENABLED).native_appearance ==
         STYLE_NATIVE_AUTO);
  assert(style_of(2, "progress", "", CSS_ENABLED).native_appearance ==
         STYLE_NATIVE_NONE);
  Sample framed = {"input", "", "type", "text", "mui-field"};
  assert(compute(themes[1], &framed, CSS_ENABLED).native_appearance ==
         STYLE_NATIVE_NONE);
  assert(style_of(1, "input", "", CSS_ENABLED).native_appearance == STYLE_NATIVE_AUTO);
  /* What a finger needs. */
  Style icon = style_of(3, "button", "mui-icon-button", CSS_ENABLED);
  assert(icon.min_width == 48 && icon.min_height == 48);
  assert(style_of(3, "label", "mui-form-label", CSS_ENABLED).min_height == 48);
  assert(style_of(4, "button", "mui-filled", CSS_ENABLED).shadows.count == 0);
  assert(style_of(0, "button", "mui-filled", CSS_ENABLED).shadows.count > 0);
}

int main(int argc, char **argv) {
  static Look first[THEMES][SAMPLES][STATES];
  int files = argc - 1, wrong = 0;
  assert(files > 1);
  /* Of rules with equal weight the last one counts, so each file is last once. */
  for (int last = files - 1; last >= 0; last--) {
    load(argv + 1, files, last);
    check_looks();
    for (int i = 0; i < SAMPLES; i++) {
      for (int j = 0; j < STATES; j++) {
        Look plain = look(themes[0], &samples[i], states[j]);
        for (int t = 0; t < THEMES; t++) {
          Look now = look(themes[t], &samples[i], states[j]);
          if (last == files - 1) {
            first[t][i][j] = now;
            continue;
          }
          for (int f = 0; f < FIELDS; f++) {
            /* A change that comes without a platform too isn't the platform's. */
            if (now.field[f] != first[t][i][j].field[f] &&
                plain.field[f] == first[0][i][j].field[f]) {
              fprintf(stderr,
                      "%s: %s.%s state %u field %d is %lx, not %lx, with %s last\n",
                      themes[t], samples[i].tag, samples[i].classes, states[j], f,
                      now.field[f], first[t][i][j].field[f], argv[last + 1]);
              wrong++;
            }
          }
        }
      }
    }
  }
  css_reset();
  assert(!wrong);
  printf("PASS platform styles are the same with each of %d files last\n", files);
  return 0;
}
