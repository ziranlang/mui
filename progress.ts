import {
  mui_progress_value,
  mui_buffered_progress_value,
  mui_circular_progress_path,
  mui_linear_progress_frame,
  mui_circular_progress_frame
} from "./progress.c";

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

export const progressValue = mui_progress_value as (
  value: number,
  min?: number,
  max?: number
) => ProgressValue | undefined;

export const bufferedProgressValue = mui_buffered_progress_value as (
  value: number,
  buffer: number,
  min?: number,
  max?: number
) => BufferedProgressValue | undefined;

export const circularProgressPath = mui_circular_progress_path as (
  percent: number,
  thickness?: number,
  rotation?: number
) => string | undefined;

export const linearProgressFrame = mui_linear_progress_frame as (
  elapsed: number,
  reverse?: boolean
) => { before: number; bar: number; after: number } | undefined;

export const circularProgressFrame = mui_circular_progress_frame as (
  elapsed: number
) => { percent: number; rotation: number } | undefined;
