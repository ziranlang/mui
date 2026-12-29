export function makeStyles(): never;

export function withStyles(): never;

export function withTheme(): never;

export function experimental_sx(): never;

export function capitalize(text: string): string;

export function setRef<T>(
  ref: ((value: T) => void) | { current: T } | null,
  value: T
): void;

export function deprecatedPropType(
  check: unknown,
  reason: string
): (...args: unknown[]) => null;

export function requirePropFactory(
  name: string,
  component?: unknown
): (required: string) => (...args: unknown[]) => null;

export function unsupportedProp(
  props: unknown,
  name: string,
  component: string,
  location: string,
  full: string
): null;

export function private_excludeVariablesFromRoot(prefix: string): string[];

export function shouldSkipGeneratingVar(keys: string[]): boolean;

export function private_createMixins(
  breakpoints: unknown,
  mixins: unknown
): Record<string, unknown>;

export function mergeSlotProps(external: unknown, defaults: unknown): any;

export function mui_transitions(
  input: unknown,
  duration: unknown,
  easing: unknown
): any;
