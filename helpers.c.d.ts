export function getOffsetTop(
  rect: { height: number },
  vertical: string | number
): number;

export function getOffsetLeft(
  rect: { width: number },
  horizontal: string | number
): number;

export function getOverlayAlpha(elevation: number): number;

export function areEqualValues(a: unknown, b: unknown): boolean;

export function isEmpty(value: unknown): boolean;

export function unstable_getUnit(value: number | string): string;

export function createStyles<T>(styles: T): T;

export function mui_compose_classes(
  slots: unknown,
  resolve: unknown,
  overrides: unknown
): unknown;
