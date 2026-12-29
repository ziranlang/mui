import { mui_serialize } from "./material-styles.c";

export { unstable_memoTheme } from "./material-styles.c";

export function css(...args: unknown[]) {
  return mui_serialize(args, 0);
}

export function keyframes(...args: unknown[]) {
  return mui_serialize(args, 1);
}
