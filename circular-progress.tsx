import { mui_circular_progress } from "./progress-ui.c";
import "./progress.c";

import { animationClock } from "../ui/animation";

import type { Element } from "ziran";

import "./progress.css";

interface CircularProgressProps {
  id: string;
  label: () => string;
  value?: () => number;
  min?: number;
  max?: number;
  size?: number | (() => number);
  thickness?: number | (() => number);
  track?: boolean;
  valueText?: () => string;
  className?: string;
}

export const CircularProgress: (props: CircularProgressProps) => Element = (props) =>
  mui_circular_progress(props, animationClock) as Element;
