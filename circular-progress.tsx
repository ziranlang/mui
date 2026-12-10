import { native } from "ziran";

import "../ui/animation";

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

export const CircularProgress: (props: CircularProgressProps) => Element =
  native("mui.CircularProgress");
