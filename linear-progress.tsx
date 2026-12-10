import { native } from "ziran";

import "../ui/animation";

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
}

export const LinearProgress: (props: LinearProgressProps) => Element =
  native("mui.LinearProgress");
