import type { Element, Resource } from "ziran";
import { mui_carousel, mui_carousel_state } from "./carousel.c";
import "./carousel.css";

/** Keep one state per mounted carousel. Use useMemo(carouselState, []) in a hook view. */
export interface CarouselState {
  readonly current: number;
}

export interface CarouselProps {
  id: string;
  state: CarouselState;
  label: () => string;
  previousLabel: () => string;
  nextLabel: () => string;
  index: () => number;
  count: () => number;
  onChange: (index: number) => void;
  /** A deliberate flick selects the previous (-1) or next (1) group instead of a slide. */
  onStrongSwipe?: (direction: number) => void;
  /** A presentation-only slide. Place interactive actions below the carousel. */
  render: (index: number, active: boolean) => Element;
  /** Packaged artwork for likely jumps beyond the mounted neighbours, in priority order. */
  preloadImages?: () => Resource[];
  scope?: () => string;
  reducedMotion?: () => boolean;
}

export const carouselState = mui_carousel_state as () => CarouselState;
export const Carousel = mui_carousel as (props: CarouselProps) => Element;
