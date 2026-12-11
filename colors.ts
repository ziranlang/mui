import {
  mui_normalize_color,
  mui_mix_color,
  mui_luminance,
  mui_contrast_ratio,
  mui_contrast_text,
  mui_create_palette
} from "./colors.c";

export const normalizeColor = mui_normalize_color as (value: string) => string;

export const mixColor = mui_mix_color as (
  a: string,
  b: string,
  amount: number
) => string;

export const luminance = mui_luminance as (value: string) => number;

export const contrastRatio = mui_contrast_ratio as (a: string, b: string) => number;

export const contrastText = mui_contrast_text as (color: string) => string;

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

export const createPalette = mui_create_palette as (
  value: string,
  dark?: boolean
) => Palette | undefined;
