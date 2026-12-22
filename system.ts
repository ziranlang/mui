import { mui_from_system_theme, mui_system_theme } from "./system.c";
import "./colors.c";
import "./theme.c";

import { readSystemTheme, systemThemeWakes } from "../theme/system";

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

const create = mui_system_theme as (
  options: ThemeOptions,
  read: () => SystemThemeResult,
  wakes: () => boolean
) => SystemThemeController;

export function systemTheme(options: ThemeOptions = {}): SystemThemeController {
  return create(options, readSystemTheme, systemThemeWakes);
}
