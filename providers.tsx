import { component, createContext, useContext, useState } from "../react";
import { createTheme, extendTheme } from "./theme-tools";
import { mui_theme_props, mui_theme_context, mui_color_context } from "./providers.c";

const Theme = /* @__PURE__ */ createContext(null);
const Scheme = /* @__PURE__ */ createContext(null);
let standard: any;

export function useTheme() {
  const theme = useContext(Theme);
  if (theme) {
    return theme;
  }
  if (!standard) {
    standard = createTheme();
  }
  return standard;
}

export function useThemeProps(options: { name: string; props: any }) {
  return mui_theme_props(useTheme(), options);
}

export function useColorScheme() {
  return useContext(Scheme);
}

function ProvideTheme(props: any) {
  const parent = useContext(Theme);
  const theme = mui_theme_context(parent, props.theme);
  if (theme.colorSchemes) {
    return (
      <CssVarsProvider theme={theme} defaultMode={props.defaultMode}>
        {props.children}
      </CssVarsProvider>
    );
  }
  return <Theme.Provider value={theme}>{props.children}</Theme.Provider>;
}

function ProvideScheme(props: any) {
  const theme = props.theme ?? extendTheme();
  const [mode, setMode] = useState(props.defaultMode ?? theme.defaultColorScheme);
  const value = mui_color_context(theme, mode, setMode);
  return (
    <Scheme.Provider value={value}>
      <Theme.Provider value={value.theme}>{props.children}</Theme.Provider>
    </Scheme.Provider>
  );
}

export const ThemeProvider = /* @__PURE__ */ component(ProvideTheme);
export const CssVarsProvider = /* @__PURE__ */ component(ProvideScheme);
export const Experimental_CssVarsProvider = CssVarsProvider;
