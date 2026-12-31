import { mui_from_system_theme, systemTheme as createSystemTheme } from "./system.c";
import type { SystemTheme, SystemThemeResult } from "../theme/types";

import type { Theme, ThemeOptions } from "./theme";

export const fromSystemTheme = mui_from_system_theme as (
  system: SystemTheme,
  options?: ThemeOptions
) => Theme | undefined;

export interface SystemThemeController {
  result: { value: SystemThemeResult };
  theme: { value: Theme | undefined };
  frame: (time: number) => boolean;
  /** The time by which frame() must run again. A changed theme can wake the window.
   *  Without it, call frame() for every picture. */
  due?: () => number;
  ready: () => boolean;
  className: () => string;
  style: () => string;
}

export const systemTheme = createSystemTheme as (
  options?: ThemeOptions
) => SystemThemeController;
