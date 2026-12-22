export declare const circularProgressFrame: (arg0: number) => { "rotation": number; "percent": number; } | undefined;
export declare const linearProgressFrame: (arg0: number, arg1?: boolean | undefined) => { "after": number; "bar": number; "before": number; } | undefined;
export declare const circularProgressPath: (arg0: number, arg1?: number | undefined, arg2?: number | undefined) => string | undefined;
export declare const bufferedProgressValue: (arg0: number, arg1: number, arg2?: number | undefined, arg3?: number | undefined) => { "buffer": { "percent": number; "max": number; "min": number; "value": number; }; "progress": { "percent": number; "max": number; "min": number; "value": number; }; } | undefined;
export declare const progressValue: (arg0: number, arg1?: number | undefined, arg2?: number | undefined) => { "percent": number; "max": number; "min": number; "value": number; } | undefined;
export type BufferedProgressValue = { "buffer": { "percent": number; "max": number; "min": number; "value": number; }; "progress": { "percent": number; "max": number; "min": number; "value": number; }; };
export type ProgressValue = { "percent": number; "max": number; "min": number; "value": number; };
