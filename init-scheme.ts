// Build the pre-hydration script for a browser document. The mounted client
// component remains separate so a later render cannot overwrite a user choice.
function literal(value: string) {
  const text = JSON.stringify(value);
  let out = "";
  for (let i = 0; i < text.length; i++) {
    const ch = text[i];
    out +=
      ch === "<"
        ? "\\u003c"
        : ch === "\u2028"
          ? "\\u2028"
          : ch === "\u2029"
            ? "\\u2029"
            : ch;
  }
  return out;
}

export function getInitColorSchemeScript(options: any = {}) {
  const key = options.colorSchemeStorageKey ?? "mui-color-scheme";
  const attribute = options.attribute ?? "data-color-scheme";
  const node = options.colorSchemeNode ?? "document.documentElement";
  const code = `(function(){try{
 const root=${node},mode=localStorage.getItem(${literal(options.modeStorageKey ?? "mui-mode")})||${literal(options.defaultMode ?? "system")};
 const light=localStorage.getItem(${literal(key + "-light")})||${literal(options.defaultLightColorScheme ?? "light")};
 const dark=localStorage.getItem(${literal(key + "-dark")})||${literal(options.defaultDarkColorScheme ?? "dark")};
 const scheme=mode==='system'?(window.matchMedia('(prefers-color-scheme: dark)').matches?dark:light):mode==='light'?light:mode==='dark'?dark:null;
 if(!scheme)return;
 const attr=${literal(attribute)}, pattern=attr==='class'?'.%s':attr==='data'?'[data-%s]':attr;
 const expand=(text,value)=>text.split('%s').join(value);
 if(pattern.startsWith('.')){const cls=pattern.slice(1);root.classList.remove(expand(cls,light),expand(cls,dark));root.classList.add(expand(cls,scheme));}
 else if(pattern.startsWith('[')){const data=pattern.slice(1,-1),split=data.indexOf('='),name=split<0?data:data.slice(0,split);let value=split<0?'':data.slice(split+1);
 if(!value){root.removeAttribute(expand(name,light));root.removeAttribute(expand(name,dark));}
 if((value[0]==="'"||value[0]==='"')&&value[0]===value[value.length-1])value=value.slice(1,-1);
 root.setAttribute(expand(name,scheme),expand(value,scheme));}
 else root.setAttribute(attr,scheme);
 }catch(e){}})();`;
  return {
    tag: "script",
    key: "mui-color-scheme-init",
    props: {
      suppressHydrationWarning: true,
      nonce: "",
      dangerouslySetInnerHTML: { __html: code }
    },
    children: [code]
  };
}
