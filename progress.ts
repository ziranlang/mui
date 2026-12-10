import { native } from "ziran";

export interface ProgressValue {
  value: number;
  min: number;
  max: number;
  percent: number;
}

export interface BufferedProgressValue {
  progress: ProgressValue;
  buffer: ProgressValue;
}

export const progressValue: (
  value: number,
  min?: number,
  max?: number
) => ProgressValue | undefined = native("mui.progressValue");

export const bufferedProgressValue: (
  value: number,
  buffer: number,
  min?: number,
  max?: number
) => BufferedProgressValue | undefined = native("mui.bufferedProgressValue");

export const circularProgressPath: (
  percent: number,
  thickness?: number,
  rotation?: number
) => string | undefined = native("mui.circularProgressPath");

export const linearProgressFrame: (
  elapsed: number,
  reverse?: boolean
) => { before: number; bar: number; after: number } | undefined = native(
  "mui.linearProgressFrame"
);

export const circularProgressFrame: (
  elapsed: number
) => { percent: number; rotation: number } | undefined = native(
  "mui.circularProgressFrame"
);
