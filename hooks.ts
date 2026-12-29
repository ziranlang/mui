import {
  createContext,
  useContext,
  useLayoutEffect,
  useRef,
  useId,
  useState,
  useCallback
} from "../react";
import { mui_event_callback, mui_controlled, mui_fork_ref, mui_chain } from "./hooks.c";

export const ButtonGroupContext = /* @__PURE__ */ createContext({});
export const ButtonGroupButtonContext = /* @__PURE__ */ createContext(undefined);
export const StepContext = /* @__PURE__ */ createContext({});
export const StepperContext = /* @__PURE__ */ createContext({});
const SelectFocusSourceContext = /* @__PURE__ */ createContext(null);
const providerOf = <T>(context: { Provider: T }) => context.Provider;
export const SelectFocusSourceProvider = /* @__PURE__ */ providerOf(
  SelectFocusSourceContext
);

export function useSelectFocusSource() {
  return useContext(SelectFocusSourceContext);
}

export function useStepContext() {
  return useContext(StepContext);
}

export function useStepperContext() {
  return useContext(StepperContext);
}

export const unstable_useEnhancedEffect = useLayoutEffect;

export function unstable_useId(override?: string) {
  const generated = useId();
  return override ?? generated;
}

export function useEventCallback<T extends (...args: any[]) => any>(handler: T): T {
  return mui_event_callback(handler, useRef, useLayoutEffect);
}

export function useControlled<T>(options: {
  controlled?: T;
  default?: T;
  name: string;
  state?: string;
}): [T, (value: T | ((previous: T) => T)) => void] {
  return mui_controlled(options, useRef, useState, useCallback);
}

export function useForkRef(...refs: any[]) {
  return mui_fork_ref(refs, useRef(undefined), useCallback);
}

export function createChainedFunction(...handlers: any[]) {
  return mui_chain(handlers);
}

export function debounce<T extends (...args: any[]) => void>(handler: T, wait = 166) {
  let timer: ReturnType<typeof setTimeout> | undefined;
  function clear() {
    if (timer !== undefined) {
      clearTimeout(timer);
      timer = undefined;
    }
  }
  function debounced(this: any, ...args: Parameters<T>) {
    clear();
    timer = setTimeout(() => {
      timer = undefined;
      handler.apply(this, args);
    }, wait);
  }
  debounced.clear = clear;
  return debounced;
}
