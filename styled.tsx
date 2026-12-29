import { component, createContext, useContext } from "../react";
import { useTheme } from "./providers";
import { mui_styled_node } from "./material-styles.c";

const Engine = /* @__PURE__ */ createContext({
  enableCssLayer: false,
  injectFirst: false
});
export const StyledEngineProvider = /* @__PURE__ */ component((props: any) => (
  <Engine.Provider
    value={{ enableCssLayer: !!props.enableCssLayer, injectFirst: !!props.injectFirst }}
  >
    {props.children}
  </Engine.Provider>
));

export function styled(target: any, options: any = {}) {
  return (...rules: any[]) =>
    component((props: any) =>
      mui_styled_node(target, options, rules, props, useTheme(), useContext(Engine))
    );
}
