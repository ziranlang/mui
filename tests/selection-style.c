#include "../../../src/ui/css/css.h"
#include <assert.h>
#include <stdio.h>

void css_font_family(Style *style, const char *value) {
  (void)value;
  style->font = 1;
  style->flags |= STYLE_FONT;
}

static void check(const char *classes, const char *type, unsigned state,
                  unsigned long outline, unsigned long accent) {
  CssNode root = {.tag = "main", .classes = classes};
  CssNode wrapper = {.tag = "span", .classes = "mui-choice", .parent = &root};
  CssAttribute attributes[] = {{"type", type}};
  CssNode input = {.tag = "input",
                   .parent = &wrapper,
                   .attributes = attributes,
                   .attribute_count = 1,
                   .state = state};
  Style root_style = {0}, wrapper_style = {0}, input_style = {0};
  css_compute(&root, &root_style);
  root.computed = &root_style;
  css_compute(&wrapper, &wrapper_style);
  wrapper.computed = &wrapper_style;
  css_compute(&input, &input_style);
  assert(wrapper_style.min_width == 44 && wrapper_style.min_height == 44);
  assert(input_style.width == 20 && input_style.height == 20);
  assert(input_style.min_width == 20 && input_style.min_height == 20);
  assert(input_style.padding[0] == 0 && input_style.padding[1] == 0);
  assert(input_style.border_color == outline);
  assert(input_style.accent == accent);
  assert(input_style.border == 2);
}

int main(int argc, char **argv) {
  assert(argc > 1);
  for (int i = 1; i < argc; i++) {
    css_add_file(argv[i]);
  }
  const char *types[] = {"checkbox", "radio"};
  for (int i = 0; i < 2; i++) {
    check("mui", types[i], CSS_ENABLED, 0x8796a5, 0x1976d2);
    check("mui", types[i], CSS_ENABLED | CSS_CHECKED, 0x1976d2, 0x1976d2);
    check("mui mui-dark", types[i], CSS_ENABLED, 0x83919d, 0x90caf9);
    check("mui mui-dark", types[i], CSS_ENABLED | CSS_CHECKED, 0x90caf9, 0x90caf9);
  }
  css_add_file("platform.css");
  css_add_text(".mui-platform-gtk{--mui-platform-field-height:34px;"
               "--mui-platform-field-padding:6px 10px}");
  check("mui mui-platform-gtk", "checkbox", CSS_ENABLED, 0x8796a5, 0x1976d2);
  css_reset();
  puts("PASS native Material facade selection CSS: 20px glyphs, 44px rows, light/dark "
       "and GTK");
  return 0;
}
