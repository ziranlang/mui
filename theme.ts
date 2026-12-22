import { mui_create_theme, mui_spacing } from "./theme.c";
import "./colors.c";

export type PaletteName =
  "primary" | "secondary" | "error" | "warning" | "info" | "success";

export type TypeVariant =
  | "h1"
  | "h2"
  | "h3"
  | "h4"
  | "h5"
  | "h6"
  | "subtitle1"
  | "subtitle2"
  | "body1"
  | "body2"
  | "button"
  | "caption"
  | "overline";

export interface TypographyOptions {
  size?: number;
  weight?: number;
  lineHeight?: number;
  letterSpacing?: number;
}

export interface ButtonTypographyOptions extends TypographyOptions {
  textTransform?: "none" | "uppercase" | "lowercase" | "capitalize";
}

export interface PaletteOptions {
  primary?: string;
  secondary?: string;
  error?: string;
  warning?: string;
  info?: string;
  success?: string;
}

export interface TypographyVariants {
  h1?: TypographyOptions;
  h2?: TypographyOptions;
  h3?: TypographyOptions;
  h4?: TypographyOptions;
  h5?: TypographyOptions;
  h6?: TypographyOptions;
  subtitle1?: TypographyOptions;
  subtitle2?: TypographyOptions;
  body1?: TypographyOptions;
  body2?: TypographyOptions;
  button?: ButtonTypographyOptions;
  caption?: TypographyOptions;
  overline?: TypographyOptions;
}

export interface ThemeOptions {
  mode?: "light" | "dark";
  palette?: PaletteOptions;
  spacing?: number;
  radius?: number;
  buttonRadius?: number;
  density?: "compact" | "standard" | "comfortable";
  typography?: TypographyVariants;
}

export interface Theme {
  className: string;
  style: string;
  spacing: number;
}

export const createTheme = mui_create_theme as (
  options?: ThemeOptions
) => Theme | undefined;

export const spacing = mui_spacing as (
  theme: Theme,
  a: number,
  b?: number,
  c?: number,
  d?: number
) => string;
