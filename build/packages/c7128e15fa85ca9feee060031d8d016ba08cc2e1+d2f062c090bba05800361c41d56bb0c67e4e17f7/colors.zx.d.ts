export declare const createPalette: (arg0: string, arg1?: boolean | undefined) => { "pressed": string; "hover": string; "onContainer": string; "container": string; "contrast": string; "dark": string; "light": string; "main": string; } | undefined;
export declare const contrastText: (arg0: string) => string;
export declare const contrastRatio: (arg0: string, arg1: string) => number;
export declare const luminance: (arg0: string) => number;
export declare const mixColor: (arg0: string, arg1: string, arg2: number) => string;
export declare const normalizeColor: (arg0: string) => string;
export type Palette = { "pressed": string; "hover": string; "onContainer": string; "container": string; "contrast": string; "dark": string; "light": string; "main": string; };
