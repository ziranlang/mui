// Generated from MUI 9.6.0 style declarations by tests/generate-theme-rules.mjs
/*
MIT License

Copyright (c) 2014 Call-Em-All

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

*/
import {
  accordionSummaryClasses,
  autocompleteClasses,
  checkboxClasses,
  filledInputClasses,
  formControlLabelClasses,
  formHelperTextClasses,
  formLabelClasses,
  inputClasses,
  listItemButtonClasses,
  menuItemClasses,
  nativeSelectClasses,
  outlinedInputClasses,
  radioClasses,
  sliderClasses,
  toggleButtonClasses
} from "./classes";

const defaultHcTokens = {
  disabled: "GrayText",
  error: "ActiveText",
  selectedBackground: "SelectedItem",
  selectedText: "SelectedItemText",
  activeBackground: "Highlight",
  activeText: "HighlightText",
  buttonBorder: "ButtonBorder",
  buttonText: "ButtonText",
  canvas: "Canvas"
};
const HCM = "@media (forced-colors: active)";

export function contrastRules(tokens: any) {
  const hcTokens = {
    disabled: tokens?.disabled ?? defaultHcTokens.disabled,
    error: tokens?.error ?? defaultHcTokens.error,
    selectedBackground:
      tokens?.selectedBackground ?? defaultHcTokens.selectedBackground,
    selectedText: tokens?.selectedText ?? defaultHcTokens.selectedText,
    activeBackground: tokens?.activeBackground ?? defaultHcTokens.activeBackground,
    activeText: tokens?.activeText ?? defaultHcTokens.activeText,
    buttonBorder: tokens?.buttonBorder ?? defaultHcTokens.buttonBorder,
    buttonText: tokens?.buttonText ?? defaultHcTokens.buttonText,
    canvas: tokens?.canvas ?? defaultHcTokens.canvas
  };
  return [
    [
      "MuiAccordionSummary",
      "root",
      {
        [`&.${accordionSummaryClasses.disabled}`]: {
          [HCM]: {
            opacity: 1
          }
        }
      }
    ],
    [
      "MuiAutocomplete",
      "listbox",
      {
        [`& .${autocompleteClasses.option}`]: {
          '&[aria-disabled="true"]': {
            [HCM]: {
              color: hcTokens.disabled,
              opacity: 1
            }
          },
          [`&.${autocompleteClasses.focused}, &.${autocompleteClasses.focusVisible}`]: {
            [HCM]: {
              forcedColorAdjust: "none",
              color: hcTokens.activeText,
              backgroundColor: hcTokens.activeBackground
            }
          },
          '&[aria-selected="true"]': {
            [HCM]: {
              forcedColorAdjust: "none",
              color: hcTokens.selectedText,
              backgroundColor: hcTokens.selectedBackground
            },
            [`&.${autocompleteClasses.focused}`]: {
              [HCM]: {
                color: hcTokens.activeText,
                backgroundColor: hcTokens.activeBackground
              }
            }
          }
        }
      }
    ],
    [
      "MuiCheckbox",
      "root",
      {
        [`&.${checkboxClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiFilledInput",
      "root",
      {
        [`&.${filledInputClasses.error}`]: {
          "&::before, &::after": {
            [HCM]: {
              borderBottomColor: hcTokens.error
            }
          }
        },
        [`&.${filledInputClasses.disabled}:before`]: {
          [HCM]: {
            borderBottomStyle: "solid",
            borderBottomColor: hcTokens.disabled
          }
        },
        [`&.${filledInputClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiFormControlLabel",
      "root",
      {
        [`& .${formControlLabelClasses.label}.${formControlLabelClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiFormHelperText",
      "root",
      {
        [`&.${formHelperTextClasses.error}`]: {
          [HCM]: {
            color: hcTokens.error
          }
        },
        [`&.${formHelperTextClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiFormLabel",
      "root",
      {
        [`&.${formLabelClasses.error}`]: {
          [HCM]: {
            color: hcTokens.error
          }
        },
        [`&.${formLabelClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiInput",
      "root",
      {
        [`&.${inputClasses.error}`]: {
          "&::before, &::after": {
            [HCM]: {
              borderBottomColor: hcTokens.error
            }
          }
        },
        [`&.${inputClasses.disabled}:before`]: {
          [HCM]: {
            borderBottomStyle: "solid",
            borderBottomColor: hcTokens.disabled
          }
        },
        [`&.${inputClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiLinearProgress",
      "root",
      {
        [HCM]: {
          forcedColorAdjust: "none",
          outline: `1px solid ${hcTokens.buttonBorder}`,
          backgroundColor: hcTokens.canvas
        }
      }
    ],
    [
      "MuiLinearProgress",
      "bar",
      {
        [HCM]: {
          backgroundColor: hcTokens.buttonText
        }
      }
    ],
    [
      "MuiLinearProgress",
      "bar2",
      {
        variants: [
          {
            props: {
              variant: "buffer"
            },
            style: {
              [HCM]: {
                backgroundColor: hcTokens.disabled
              }
            }
          }
        ]
      }
    ],
    [
      "MuiInputBase",
      "input",
      {
        [HCM]: {
          "&::placeholder": {
            opacity: 1
          }
        }
      }
    ],
    [
      "MuiMenuItem",
      "root",
      {
        [`&.${menuItemClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled,
            opacity: 1
          }
        },
        [`&.${menuItemClasses.focusVisible}, &:hover`]: {
          [HCM]: {
            forcedColorAdjust: "none",
            color: hcTokens.activeText,
            backgroundColor: hcTokens.activeBackground,
            outline: "none"
          }
        },
        [`&.${menuItemClasses.selected}`]: {
          [HCM]: {
            forcedColorAdjust: "none",
            color: hcTokens.selectedText,
            backgroundColor: hcTokens.selectedBackground
          }
        },
        [`&.${menuItemClasses.selected}.${menuItemClasses.focusVisible}, &.${menuItemClasses.selected}:hover`]:
          {
            [HCM]: {
              color: hcTokens.activeText,
              backgroundColor: hcTokens.activeBackground
            }
          }
      }
    ],
    [
      "MuiListItemIcon",
      "root",
      {
        [HCM]: {
          color: "inherit"
        }
      }
    ],
    [
      "MuiListItemButton",
      "root",
      {
        [`&.${listItemButtonClasses.focusVisible}, &:hover`]: {
          [HCM]: {
            forcedColorAdjust: "none",
            color: hcTokens.activeText,
            backgroundColor: hcTokens.activeBackground
          }
        },
        [`&.${listItemButtonClasses.selected}`]: {
          [HCM]: {
            forcedColorAdjust: "none",
            color: hcTokens.selectedText,
            backgroundColor: hcTokens.selectedBackground
          }
        },
        [`&.${listItemButtonClasses.selected}.${listItemButtonClasses.focusVisible}, &.${listItemButtonClasses.selected}:hover`]:
          {
            [HCM]: {
              color: hcTokens.activeText,
              backgroundColor: hcTokens.activeBackground
            }
          }
      }
    ],
    [
      "MuiNativeSelect",
      "icon",
      {
        [`&.${nativeSelectClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiOutlinedInput",
      "root",
      {
        [`&.${outlinedInputClasses.error} .${outlinedInputClasses.notchedOutline}`]: {
          [HCM]: {
            borderColor: hcTokens.error
          }
        },
        [`&.${outlinedInputClasses.disabled} .${outlinedInputClasses.notchedOutline}`]:
          {
            [HCM]: {
              borderColor: hcTokens.disabled
            }
          },
        [`&.${outlinedInputClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiRadio",
      "root",
      {
        [`&.${radioClasses.disabled}`]: {
          [HCM]: {
            color: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiSlider",
      "track",
      ({ ownerState }: any) => ({
        ...(ownerState.disabled && {
          [HCM]: {
            borderColor: hcTokens.disabled
          }
        })
      })
    ],
    [
      "MuiSlider",
      "thumb",
      {
        [`&.${sliderClasses.disabled}`]: {
          [HCM]: {
            borderColor: hcTokens.disabled
          }
        }
      }
    ],
    [
      "MuiSwitch",
      "track",
      ({ ownerState }: any) => ({
        ...(ownerState.disabled && {
          [HCM]: {
            borderColor: hcTokens.disabled
          }
        })
      })
    ],
    [
      "MuiSwitch",
      "thumb",
      ({ ownerState }: any) => ({
        ...(ownerState.disabled && {
          [HCM]: {
            borderColor: hcTokens.disabled
          }
        })
      })
    ],
    [
      "MuiButtonBase",
      "root",
      {
        // Restore the focus outline in HCM since the ripple is not visible.
        // Also handle components where the focusable element is a hidden inner input (Checkbox, Radio, Switch).
        [HCM]: {
          "&:focus-visible, &:focus-within:has(input:focus-visible)": {
            outline: `5px auto ${hcTokens.activeBackground}`
          }
        }
      }
    ],
    [
      "MuiTooltip",
      "tooltip",
      {
        [HCM]: {
          border: `1px solid ${hcTokens.buttonText}`
        }
      }
    ],
    [
      "MuiToggleButton",
      "root",
      {
        [`&.${toggleButtonClasses.selected}`]: {
          [HCM]: {
            forcedColorAdjust: "none",
            color: hcTokens.activeText,
            backgroundColor: hcTokens.activeBackground,
            borderColor: hcTokens.activeBackground
          },
          "&:hover": {
            [HCM]: {
              backgroundColor: hcTokens.activeBackground,
              borderColor: hcTokens.buttonBorder
            }
          }
        }
      }
    ]
  ];
}
