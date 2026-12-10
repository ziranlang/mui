import { native } from "ziran";

import { readSystemTheme } from "../theme/system";

import type { SystemTheme, SystemThemeResult } from "../theme/types";

import type { Theme, ThemeOptions } from "./theme";

export const fromSystemTheme: (
  system: SystemTheme,
  options?: ThemeOptions
) => Theme | undefined = native("mui.fromSystemTheme");

interface SystemThemeController {
  result: { value: SystemThemeResult };
  theme: { value: Theme | undefined };
  frame: (time: number) => boolean;
  ready: () => boolean;
  className: () => string;
  style: () => string;
}

const create: (
  options: ThemeOptions,
  read: () => SystemThemeResult
) => SystemThemeController = native("mui.systemTheme");

export function systemTheme(options: ThemeOptions = {}): SystemThemeController {
  return create(options, readSystemTheme);
}
