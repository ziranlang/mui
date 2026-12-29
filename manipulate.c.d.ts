export interface MaterialColor {
  type: string;
  values: number[];
  colorSpace?: string;
}

export function unstable_toUnitless(input: string | number): number;

export function decomposeColor(color: string | MaterialColor): MaterialColor;

export function recomposeColor(color: MaterialColor): string;

export function hexToRgb(color: string): string;

export function rgbToHex(color: string): string;

export function hslToRgb(color: string): string;

export function getLuminance(color: string): number;

export function getContrastRatio(fg: string, bg: string): number;

export function alpha(color: string, amount: number): string;

export function lighten(color: string, amount: number): string;

export function darken(color: string, amount: number): string;

export function mui_emphasize(color: string, amount?: number): string;
