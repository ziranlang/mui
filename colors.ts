import { native } from "ziran";

import "../color/rgb";

export const normalizeColor: (value: string) => string = native("mui.normalizeColor");

export const mixColor: (a: string, b: string, amount: number) => string =
  native("mui.mixColor");

export const luminance: (value: string) => number = native("mui.luminance");

export const contrastRatio: (a: string, b: string) => number =
  native("mui.contrastRatio");

export const contrastText: (color: string) => string = native("mui.contrastText");

export interface Palette {
  main: string;
  light: string;
  dark: string;
  contrast: string;
  container: string;
  onContainer: string;
  hover: string;
  pressed: string;
}

export const createPalette: (value: string, dark?: boolean) => Palette | undefined =
  native("mui.createPalette");
