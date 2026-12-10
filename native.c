#include "native.h"

void mui_colors_register(ZxRuntime *r);
void mui_theme_register(ZxRuntime *r);
void mui_system_register(ZxRuntime *r);
void mui_controls_register(ZxRuntime *r);
void mui_forms_register(ZxRuntime *r);
void mui_tabs_register(ZxRuntime *r);
void mui_menu_register(ZxRuntime *r);
void mui_language_register(ZxRuntime *r);
void mui_progress_register(ZxRuntime *r);
void mui_progress_ui_register(ZxRuntime *r);
void mui_snackbar_register(ZxRuntime *r);

void zx_mui_register(ZxRuntime *r, void *host) {
  (void)host;
  mui_colors_register(r);
  mui_theme_register(r);
  mui_system_register(r);
  mui_controls_register(r);
  mui_forms_register(r);
  mui_tabs_register(r);
  mui_menu_register(r);
  mui_language_register(r);
  mui_progress_register(r);
  mui_progress_ui_register(r);
  mui_snackbar_register(r);
}
