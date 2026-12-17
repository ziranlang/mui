import { mui_linear_progress } from "./progress-ui.c";
import "./progress.c";

import { animationClock } from "../ui/animation";

import type { Element } from "ziran";

import "./progress.css";

interface LinearProgressProps {
  id: string;
  label: () => string;
  value?: () => number;
  min?: number;
  max?: number;
  buffer?: () => number;
  reverse?: boolean;
  valueText?: () => string;
  className?: string;
  /** Runs on the existing host, after the built-in indeterminate clock. */
  onFrame?: (time: number) => boolean | void | { bindings: true };
}

export const LinearProgress: (props: LinearProgressProps) => Element = (props) =>
  mui_linear_progress(props, animationClock) as Element;
