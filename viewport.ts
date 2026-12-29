import { useEffect, useRef, useState, useMemo } from "../react";
import { useTheme, useThemeProps } from "./providers";
import { mui_viewport_query, mui_scroll_threshold } from "./viewport.c";
import { ownerWindow } from "./document.c";

export function useMediaQuery(
  input: string | ((theme: any) => string),
  props: any = {}
) {
  const theme = useTheme(),
    options = useThemeProps({ name: "MuiUseMediaQuery", props });
  const raw = typeof input === "function" ? input(theme) : input;
  const query = raw.startsWith("@media") ? raw.slice(6).trim() : raw;
  const media = useMemo(
    () => (options.matchMedia ? options.matchMedia(query) : null),
    [query, options.matchMedia]
  );
  const [, notify] = useState(0);
  useEffect(() => {
    if (!media) {
      return;
    }
    const update = () => notify((n: number) => n + 1);
    media.addEventListener("change", update);
    return () => media.removeEventListener("change", update);
  }, [media]);
  return media
    ? media.matches
    : options.matchMedia === null
      ? !!options.defaultMatches
      : mui_viewport_query(query);
}

export function useScrollTrigger(options: any = {}) {
  const {
    target = ownerWindow(null),
    getTrigger = mui_scroll_threshold,
    ...other
  } = options;
  const store = useRef<any>(undefined);
  const [trigger, set] = useState<boolean>(() => getTrigger(store, other));
  useEffect(() => {
    if (target === null) {
      set(false);
      return;
    }
    const scroll = () => set(getTrigger(store, { target, ...other }));
    scroll();
    target.addEventListener("scroll", scroll, { passive: true });
    return () => target.removeEventListener("scroll", scroll, { passive: true });
  }, [target, getTrigger, JSON.stringify(other)]);
  return trigger;
}
