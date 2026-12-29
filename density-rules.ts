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
  switchClasses,
  toggleButtonGroupClasses,
  paginationItemClasses,
  breadcrumbsClasses,
  buttonBaseClasses,
  tabClasses,
  stepLabelClasses,
  tablePaginationClasses,
  tableCellClasses,
  accordionSummaryClasses,
  inputLabelClasses,
  autocompleteClasses,
  outlinedInputClasses,
  inputBaseClasses,
  filledInputClasses,
  inputClasses,
  selectClasses,
  nativeSelectClasses,
  formControlLabelClasses,
  inputAdornmentClasses,
  listItemIconClasses,
  listItemAvatarClasses,
  listItemButtonClasses,
  dialogTitleClasses,
  cardContentClasses,
  dividerClasses,
  listItemTextClasses
} from "./classes";
import { mui_density_slot, mui_density_defaults } from "./density.c";

export function emitComponentDensity(enhanced: any) {
  const touchTarget = enhanced.vars?.touchTarget ?? enhanced.touchTarget;
  const iconSize = enhanced.vars?.iconSize ?? enhanced.iconSize;
  const { spacing } = enhanced;
  const tableRowHeight = `calc(${touchTarget} + 2*${spacing("xxSmall")})`;
  const tableRowHeightDense = `calc(${touchTarget} + ${spacing("xxSmall")})`;
  const tinyBox = `calc(${touchTarget} - ${spacing("small")})`;
  const miniBox = `calc(${touchTarget} - ${spacing("xSmall")})`;
  const smallBox = `calc(${touchTarget} - ${spacing("xxSmall")})`;
  const largeBox = `calc(${touchTarget} + ${spacing("small")})`;
  const hugeBox = `calc(${touchTarget} + ${spacing("medium")})`;
  const iconSmall = `calc(${iconSize} - ${spacing("xxSmall")})`;
  const iconLarge = `calc(${iconSize} + 8px)`;
  const inputMediumPadBlock = `calc((${touchTarget} - 1lh) / 2)`;
  const wcagTargetSize = "24px";
  const smallTargetBox = `max(${wcagTargetSize}, ${smallBox})`;
  const buttonSpinnerSize = 16;
  const tooltipArrowSize = 10;
  const borderWidth = "1px";
  const shrinkLabelOverhang = "0.28lh";
  const shrinkLabelY = (contentTop: string) =>
    `clamp(-0.475lh, (${contentTop} - ${shrinkLabelOverhang}) * 999, -0.375lh)`;
  const collapsedBreadcrumbButton = `& li:not(.${breadcrumbsClasses.li})>.${buttonBaseClasses.root}`;
  const inputSmallPadBlock = `calc((${touchTarget} - ${spacing("xxSmall")} - 1lh) / 2)`;
  const filledInputMediumPadTop = `calc(${spacing("medium")} + (${touchTarget} - 1lh) / 2)`;
  const filledInputSmallPadTop = `calc(${spacing("medium")} + (${touchTarget} - 1lh) / 4)`;
  // With modularCssLayers, the theme layer beats Select's own resets in the
  // components layer whatever their specificity, so these rules skip Select.
  // :where() keeps the specificity unchanged when layers are off.
  const notSelectInput = `&:where(:not(.${selectClasses.select}, .${nativeSelectClasses.select}))`;
  const notAutoHeightInput = `&:where(:not(.${selectClasses.select}, .${nativeSelectClasses.multiple}))`;
  const notSelectRoot = `&:where(:not(.${selectClasses.root}))`;
  // The rtl stylis plugin only mirrors numeric translate() literals, so the
  // var-based inline offsets carry their own sign.
  const dirSign = enhanced.direction === "rtl" ? -1 : 1;
  const { pxToRem, body2 } = enhanced.typography;
  const sharedCheckboxRadio = {
    padding: 0,
    width: touchTarget,
    height: touchTarget,
    [`.${formControlLabelClasses.labelPlacementEnd}:has(&)`]: {
      "--_labelMarginLeft": `calc((${touchTarget} - ${iconSize}) / -2)`
    },
    [`.${formControlLabelClasses.labelPlacementStart}:has(&)`]: {
      "--_labelMarginRight": `calc((${touchTarget} - ${iconSize}) / -2)`
    },
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          width: smallTargetBox,
          height: smallTargetBox,
          [`.${formControlLabelClasses.labelPlacementEnd}:has(&)`]: {
            "--_labelMarginLeft": `calc((${smallTargetBox} - ${iconSmall}) / -2)`
          },
          [`.${formControlLabelClasses.labelPlacementStart}:has(&)`]: {
            "--_labelMarginRight": `calc((${smallTargetBox} - ${iconSmall}) / -2)`
          }
        }
      },
      {
        props: {
          edge: "start"
        },
        style: {
          marginLeft: `calc((${iconSize} - ${touchTarget}) / 2)`
        }
      },
      {
        props: {
          edge: "start",
          size: "small"
        },
        style: {
          marginLeft: `calc((${iconSmall} - ${smallTargetBox}) / 2)`
        }
      },
      {
        props: {
          edge: "end"
        },
        style: {
          marginRight: `calc((${iconSize} - ${touchTarget}) / 2)`
        }
      },
      {
        props: {
          edge: "end",
          size: "small"
        },
        style: {
          marginRight: `calc((${iconSmall} - ${smallTargetBox}) / 2)`
        }
      }
    ]
  };
  mui_density_slot(enhanced.components, "MuiChip", "deleteIcon", {
    position: "relative",
    margin: 0,
    width: "var(--_childSize)",
    height: "var(--_childSize)",
    marginRight: "var(--_offset)",
    fontSize: 22,
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          fontSize: 16
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiAccordionSummary", "root", {
    minHeight: touchTarget,
    padding: `0 ${spacing("xSmall")}`,
    variants: [
      {
        props: ({ ownerState }: any) => !ownerState.disableGutters,
        style: {
          [`&.${accordionSummaryClasses.expanded}`]: {
            minHeight: touchTarget
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiAccordionSummary", "content", {
    marginBlock: spacing("xxSmall"),
    alignItems: "center",
    gap: spacing("xSmall"),
    variants: [
      {
        props: {
          disableGutters: false
        },
        style: {
          [`&.${accordionSummaryClasses.expanded}`]: {
            marginBlock: spacing("xxSmall")
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiAccordionDetails", "root", {
    padding: `${spacing("xxSmall")} ${spacing("small")} ${spacing("small")}`
  });
  mui_density_slot(enhanced.components, "MuiButton", "root", {
    ...enhanced.typography?.button,
    paddingBlock: 0,
    gap: spacing("xSmall"),
    paddingInline: "var(--_padInline)",
    "--_padInline": spacing("medium"),
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          minHeight: smallBox,
          "--_padInline": spacing("small"),
          "--_touchMargin": `max(0px, (${wcagTargetSize} - ${smallBox}) / 2)`,
          marginBlock: "var(--_touchMargin)",
          "&::before": {
            content: '""',
            position: "absolute",
            top: "50%",
            insetInline: 0,
            height: `max(100%, ${wcagTargetSize})`,
            transform: "translateY(-50%)"
          }
        }
      },
      {
        props: {
          size: "medium"
        },
        style: {
          minHeight: touchTarget
        }
      },
      {
        props: {
          size: "large"
        },
        style: {
          minHeight: largeBox,
          "--_padInline": spacing("large")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiButton", "startIcon", {
    margin: 0,
    "& > *:nth-of-type(1)": {
      fontSize: "0.8lh"
    },
    variants: [
      {
        props: {
          loading: true,
          loadingPosition: "start",
          fullWidth: true
        },
        style: {
          marginRight: `calc(-${buttonSpinnerSize}px - ${spacing("xSmall")})`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiButton", "endIcon", {
    margin: 0,
    "& > *:nth-of-type(1)": {
      fontSize: "0.8lh"
    },
    variants: [
      {
        props: {
          loading: true,
          loadingPosition: "end",
          fullWidth: true
        },
        style: {
          marginLeft: `calc(-${buttonSpinnerSize}px - ${spacing("xSmall")})`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiButton", "loadingIndicator", {
    variants: [
      {
        props: {
          loadingPosition: "start"
        },
        style: {
          left: `calc(var(--_padInline) + 0.4lh - ${buttonSpinnerSize / 2}px)`
        }
      },
      {
        props: {
          loadingPosition: "end"
        },
        style: {
          right: `calc(var(--_padInline) + 0.4lh - ${buttonSpinnerSize / 2}px)`
        }
      },
      {
        props: {
          loadingPosition: "start",
          fullWidth: true
        },
        style: {
          left: `calc(${buttonSpinnerSize / 2}px - 0.4lh)`
        }
      },
      {
        props: {
          loadingPosition: "end",
          fullWidth: true
        },
        style: {
          right: `calc(${buttonSpinnerSize / 2}px - 0.4lh)`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiIconButton", "root", {
    padding: 0,
    fontSize: iconSize,
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          fontSize: iconSmall,
          minWidth: smallBox,
          minHeight: smallBox,
          margin: `max(0px, (${wcagTargetSize} - ${smallBox}) / 2)`,
          "&::before": {
            content: '""',
            position: "absolute",
            top: "50%",
            left: "50%",
            width: `max(100%, ${wcagTargetSize})`,
            height: `max(100%, ${wcagTargetSize})`,
            transform: "translate(-50%, -50%)"
          }
        }
      },
      {
        props: {
          size: "medium"
        },
        style: {
          minWidth: touchTarget,
          minHeight: touchTarget
        }
      },
      {
        props: {
          size: "large"
        },
        style: {
          fontSize: iconLarge,
          minWidth: largeBox,
          minHeight: largeBox
        }
      },
      {
        props: {
          edge: "start"
        },
        style: {
          marginLeft: `calc((${iconSize} - ${touchTarget}) / 2)`
        }
      },
      {
        props: {
          edge: "end"
        },
        style: {
          marginRight: `calc((${iconSize} - ${touchTarget}) / 2)`
        }
      },
      {
        props: {
          edge: "start",
          size: "small"
        },
        style: {
          marginLeft: `calc((${iconSize} - ${smallBox}) / 2)`
        }
      },
      {
        props: {
          edge: "end",
          size: "small"
        },
        style: {
          marginRight: `calc((${iconSize} - ${smallBox}) / 2)`
        }
      },
      {
        props: {
          edge: "start",
          size: "large"
        },
        style: {
          marginLeft: `calc((${iconSize} - ${largeBox}) / 2)`
        }
      },
      {
        props: {
          edge: "end",
          size: "large"
        },
        style: {
          marginRight: `calc((${iconSize} - ${largeBox}) / 2)`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiButtonGroup", "root", {
    variants: [
      {
        props: {
          size: "small",
          orientation: "horizontal"
        },
        style: {
          marginBlock: `max(0px, (${wcagTargetSize} - ${smallBox}) / 2)`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiButtonGroup", "grouped", {
    minWidth: touchTarget,
    "--_touchMargin": "0px",
    variants: [
      {
        props: {
          size: "small",
          orientation: "vertical"
        },
        style: {
          minHeight: smallTargetBox,
          "&::before": {
            content: "none"
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiSvgIcon", "root", {
    variants: [
      {
        props: {
          fontSize: "small"
        },
        style: {
          fontSize: iconSmall
        }
      },
      {
        props: {
          fontSize: "medium"
        },
        style: {
          fontSize: iconSize
        }
      },
      {
        props: {
          fontSize: "large"
        },
        style: {
          fontSize: iconLarge
        }
      }
    ]
  });
  const smUp = enhanced.breakpoints.up("sm");
  const menuItemHeight = `max(28px, ${touchTarget})`;
  mui_density_slot(enhanced.components, "MuiMenuItem", "root", {
    paddingBlock: spacing("xxSmall"),
    variants: [
      {
        props: {
          dense: false
        },
        style: {
          minHeight: menuItemHeight,
          gap: spacing("xSmall"),
          [smUp]: {
            minHeight: menuItemHeight
          }
        }
      },
      {
        props: {
          disableGutters: false
        },
        style: {
          paddingInline: spacing("xSmall")
        }
      },
      {
        props: {
          dense: true
        },
        style: {
          gap: spacing("xSmall"),
          minHeight: `max(24px, ${smallBox})`,
          [`& .${listItemIconClasses.root}`]: {
            minWidth: "0.8lh"
          },
          [`& .${listItemIconClasses.root} svg`]: {
            fontSize: "0.8lh"
          },
          [`& .${listItemTextClasses.inset}`]: {
            paddingLeft: `calc(0.8lh + ${spacing("xSmall")})`
          },
          [`& + .${dividerClasses.inset}`]: {
            fontFamily: body2?.fontFamily,
            fontSize: body2?.fontSize,
            lineHeight: body2?.lineHeight,
            marginLeft: `calc(0.8lh + 2*${spacing("xSmall")})`
          }
        }
      }
    ],
    [`& + .${dividerClasses.inset}`]: {
      marginLeft: `calc(${iconSize} + 2*${spacing("xSmall")})`
    },
    [`& .${listItemTextClasses.inset}`]: {
      paddingLeft: `calc(${iconSize} + ${spacing("xSmall")})`
    },
    [`& .${listItemIconClasses.root}`]: {
      minWidth: iconSize
    }
  });
  mui_density_slot(enhanced.components, "MuiTooltip", "tooltip", {
    variants: [
      {
        props: ({ ownerState }: any) => !ownerState.touch,
        style: {
          ...enhanced.typography?.caption,
          lineHeight: 16 / 12,
          padding: `${spacing("xSmall")} ${spacing("small")}`,
          "--_spacing": "4px"
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.arrow && !ownerState.touch,
        style: {
          "--_spacing": `calc(4px + ${tooltipArrowSize}px / 2)`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiTooltip", "arrow", {
    fontSize: `${tooltipArrowSize}px`
  });
  mui_density_slot(enhanced.components, "MuiInputBase", "root", {
    lineHeight: enhanced.typography?.body1?.lineHeight,
    gap: spacing("xSmall"),
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          gap: spacing("xxSmall")
        }
      },
      {
        props: {
          multiline: true
        },
        style: {
          paddingBlock: spacing("xxSmall"),
          [`:has(.${inputAdornmentClasses.positionStart})`]: {
            alignItems: "flex-start"
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiInputBase", "input", {
    paddingBlock: inputMediumPadBlock,
    variants: [
      {
        props: {
          multiline: false
        },
        style: {
          [notAutoHeightInput]: {
            height: "1lh"
          }
        }
      },
      {
        props: {
          size: "small"
        },
        style: {
          paddingBlock: inputSmallPadBlock
        }
      },
      {
        props: {
          multiline: true
        },
        style: {
          paddingBlock: 0
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiOutlinedInput", "root", {
    "--_outlinedInputPadBlock": inputMediumPadBlock,
    [`.${inputLabelClasses.root}:has(~ &)`]: {
      "--_restY": inputMediumPadBlock,
      "--_inlinePad":
        dirSign === 1 ? spacing("small") : `calc(-1 * ${spacing("small")})`
    },
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          "--_outlinedInputPadBlock": inputSmallPadBlock,
          [`.${inputLabelClasses.root}:has(~ &)`]: {
            "--_restY": inputSmallPadBlock
          }
        }
      },
      {
        props: {
          multiline: true
        },
        style: {
          paddingBlock: "var(--_outlinedInputPadBlock)",
          paddingInline: spacing("small")
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.startAdornment,
        style: {
          paddingLeft: spacing("small")
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.endAdornment,
        style: {
          [notSelectRoot]: {
            "--_trailingPad": spacing("small")
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiOutlinedInput", "input", {
    paddingBlock: "var(--_outlinedInputPadBlock)",
    paddingLeft: spacing("small"),
    [notSelectInput]: {
      paddingRight: spacing("small")
    },
    variants: [
      {
        props: {
          multiline: true
        },
        style: {
          paddingBlock: 0,
          paddingLeft: 0,
          [notSelectInput]: {
            paddingRight: 0
          }
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.startAdornment,
        style: {
          paddingLeft: 0
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.endAdornment,
        style: {
          [notSelectInput]: {
            paddingRight: 0
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiFilledInput", "input", {
    paddingTop: "var(--_filledInputPadTop)",
    paddingBottom: "var(--_filledInputPadBottom)",
    paddingLeft: spacing("small"),
    [notSelectInput]: {
      paddingRight: spacing("small")
    },
    variants: [
      {
        props: {
          hiddenLabel: true
        },
        style: {
          paddingBlock: inputMediumPadBlock
        }
      },
      {
        props: {
          hiddenLabel: true,
          size: "small"
        },
        style: {
          paddingBlock: inputSmallPadBlock
        }
      },
      {
        props: {
          multiline: true
        },
        style: {
          paddingBlock: 0,
          paddingLeft: 0,
          [notSelectInput]: {
            paddingRight: 0
          }
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.startAdornment,
        style: {
          paddingLeft: 0
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.endAdornment,
        style: {
          [notSelectInput]: {
            paddingRight: 0
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiFilledInput", "root", {
    "--_filledInputPadTop": filledInputMediumPadTop,
    "--_filledInputPadBottom": inputMediumPadBlock,
    [`.${inputLabelClasses.root}:has(~ &)`]: {
      "--_restY": `calc((${filledInputMediumPadTop} + ${inputMediumPadBlock}) / 2)`,
      "--_shrinkY": "6px",
      "--_inlinePad":
        dirSign === 1 ? spacing("small") : `calc(-1 * ${spacing("small")})`
    },
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          "--_filledInputPadTop": filledInputSmallPadTop,
          "--_filledInputPadBottom": inputSmallPadBlock,
          [`.${inputLabelClasses.root}:has(~ &)`]: {
            "--_restY": `calc((${filledInputSmallPadTop} + ${inputSmallPadBlock}) / 2)`,
            "--_shrinkY": "4px"
          }
        }
      },
      {
        props: {
          multiline: true
        },
        style: {
          paddingTop: "var(--_filledInputPadTop)",
          paddingBottom: "var(--_filledInputPadBottom)",
          paddingInline: spacing("small")
        }
      },
      {
        props: {
          multiline: true,
          hiddenLabel: true
        },
        style: {
          paddingBlock: inputMediumPadBlock
        }
      },
      {
        props: {
          multiline: true,
          hiddenLabel: true,
          size: "small"
        },
        style: {
          paddingBlock: inputSmallPadBlock
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.startAdornment,
        style: {
          paddingLeft: spacing("small")
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.endAdornment,
        style: {
          [notSelectRoot]: {
            "--_trailingPad": spacing("small")
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiInput", "root", {
    "--_inputPadBlock": inputMediumPadBlock,
    [`.${inputLabelClasses.root}:has(~ &)`]: {
      "--_restY": `calc(${spacing("small")} + ${inputMediumPadBlock})`
    },
    variants: [
      {
        props: ({ ownerState }: any) => !!ownerState.formControl,
        style: {
          [`label + &, .${inputLabelClasses.root} + &`]: {
            marginTop: spacing("small")
          }
        }
      },
      {
        props: {
          size: "small"
        },
        style: {
          "--_inputPadBlock": inputSmallPadBlock,
          [`.${inputLabelClasses.root}:has(~ &)`]: {
            "--_restY": `calc(${spacing("small")} + ${inputSmallPadBlock})`
          }
        }
      },
      {
        props: {
          multiline: true
        },
        style: {
          paddingBlock: "var(--_inputPadBlock)"
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiInput", "input", {
    paddingBlock: "var(--_inputPadBlock)",
    variants: [
      {
        props: {
          multiline: true
        },
        style: {
          paddingBlock: 0
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiInputLabel", "root", {
    variants: [
      {
        props: {
          variant: "standard"
        },
        style: {
          "--_restY": "20px"
        }
      },
      {
        props: {
          variant: "standard",
          size: "small"
        },
        style: {
          "--_restY": "17px"
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.formControl,
        style: {
          transform: "translate(0, var(--_restY)) scale(1)"
        }
      },
      {
        props: {
          shrink: true
        },
        style: {
          transform: "translate(0, -1.5px) scale(0.75)"
        }
      },
      {
        props: {
          variant: "filled"
        },
        style: {
          "--_inlinePad": `${dirSign * 12}px`,
          "--_restY": "16px",
          "--_shrinkY": "7px",
          transform: "translate(var(--_inlinePad), var(--_restY)) scale(1)"
        }
      },
      {
        props: {
          variant: "filled",
          size: "small"
        },
        style: {
          "--_restY": "13px",
          "--_shrinkY": "4px"
        }
      },
      {
        props: {
          variant: "filled",
          shrink: true
        },
        style: {
          transform: "translate(var(--_inlinePad), var(--_shrinkY)) scale(0.75)"
        }
      },
      {
        props: {
          variant: "outlined"
        },
        style: {
          "--_inlinePad": `${dirSign * 14}px`,
          "--_restY": "16px",
          transform: "translate(var(--_inlinePad), var(--_restY)) scale(1)"
        }
      },
      {
        props: {
          variant: "outlined",
          size: "small"
        },
        style: {
          "--_restY": "9px"
        }
      },
      {
        props: {
          variant: "outlined",
          shrink: true
        },
        style: {
          // The x offset needs dirSign: the rtl stylis plugin (cssjanus) cannot
          // mirror a translate() that contains clamp(), so it leaves 14px as is.
          transform: `translate(${dirSign * 14}px, ${shrinkLabelY(`var(--_labelContentTop, ${inputMediumPadBlock})`)}) scale(0.75)`
        }
      },
      {
        props: {
          variant: "outlined",
          shrink: true,
          size: "small"
        },
        style: {
          transform: `translate(${dirSign * 14}px, ${shrinkLabelY(`var(--_labelContentTop, ${inputSmallPadBlock})`)}) scale(0.75)`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiFormGroup", "root", {
    columnGap: spacing("medium")
  });
  mui_density_slot(enhanced.components, "MuiFormLabel", "root", {
    lineHeight: enhanced.typography?.body1?.lineHeight
  });
  mui_density_slot(enhanced.components, "MuiFormHelperText", "root", {
    marginTop: spacing("xSmall"),
    variants: [
      {
        props: {
          contained: true
        },
        style: {
          marginInline: spacing("xSmall")
        }
      },
      {
        props: {
          size: "small"
        },
        style: {
          marginTop: spacing("xxSmall")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiInputAdornment", "root", {
    variants: [
      {
        props: {
          position: "start"
        },
        style: {
          margin: 0
        }
      },
      {
        props: {
          position: "end"
        },
        style: {
          margin: 0
        }
      },
      {
        props: {
          variant: "filled"
        },
        style: {
          [`&.${inputAdornmentClasses.positionStart}&:not(.${inputAdornmentClasses.hiddenLabel})`]:
            {
              marginTop:
                "calc(var(--_filledInputPadTop, 18px) - var(--_filledInputPadBottom, 2px))"
            },
          [`.${inputBaseClasses.multiline} &.${inputAdornmentClasses.positionStart}&:not(.${inputAdornmentClasses.hiddenLabel})`]:
            {
              marginTop: 0
            }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiFormControlLabel", "root", {
    marginLeft: "var(--_labelMarginLeft, 0px)",
    marginRight: "var(--_labelMarginRight, 0px)"
  });
  mui_density_slot(enhanced.components, "MuiCheckbox", "root", sharedCheckboxRadio);
  mui_density_slot(enhanced.components, "MuiRadio", "root", sharedCheckboxRadio);
  mui_density_slot(enhanced.components, "MuiBreadcrumbs", "ol", {
    gap: spacing("xSmall"),
    "*:where(&) :where(a)": {
      display: "inline-flex",
      paddingInline: spacing("xSmall")
    },
    [collapsedBreadcrumbButton]: {
      paddingInline: spacing("xSmall"),
      height: touchTarget,
      margin: 0,
      "& svg": {
        width: "1em",
        height: "1em"
      }
    }
  });
  mui_density_slot(enhanced.components, "MuiBreadcrumbs", "li", {
    [`&:has(a:not(.${buttonBaseClasses.root}))`]: {
      lineHeight: touchTarget
    },
    "&:not(:has(a))": {
      paddingInline: spacing("xSmall")
    }
  });
  mui_density_slot(enhanced.components, "MuiBreadcrumbs", "separator", {
    marginInline: 0
  });
  mui_density_slot(enhanced.components, "MuiToggleButton", "root", {
    ...enhanced.typography?.button,
    "--_size": touchTarget,
    paddingBlock: 0,
    minHeight: "var(--_size)",
    minWidth: "var(--_size)",
    paddingInline: `calc((var(--_size) - ${iconSize} - 2 * ${borderWidth}) / 2)`,
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          "--_size": smallBox,
          "--_touchMargin": `max(0px, (${wcagTargetSize} - ${smallBox}) / 2)`,
          margin: "var(--_touchMargin)",
          [`&:not(.${toggleButtonGroupClasses.grouped})`]: {
            "&::before": {
              content: '""',
              position: "absolute",
              top: "50%",
              left: "50%",
              width: `max(100%, ${wcagTargetSize})`,
              height: `max(100%, ${wcagTargetSize})`,
              transform: "translate(-50%, -50%)"
            }
          },
          [`&.${toggleButtonGroupClasses.grouped}`]: {
            "--_size": smallTargetBox,
            "--_touchMargin": "0px"
          }
        }
      },
      {
        props: {
          size: "large"
        },
        style: {
          "--_size": largeBox
        }
      }
    ]
  });
  const switchPullIn = `calc((${spacing("medium")} - ${touchTarget}) / 2)`;
  const switchSmallPullIn = `calc((${spacing("medium")} - 4px - ${smallTargetBox}) / 2)`;
  const switchThumbPadding = "calc((var(--_touchSize) - var(--_thumbHeight)) / 2)";
  const switchCheckedTransform = `translateX(calc(${dirSign} * (var(--_trackWidth) - var(--_trackHeight) - (var(--_thumbWidth) - var(--_thumbHeight)))))`;
  mui_density_slot(enhanced.components, "MuiSwitch", "root", {
    "--_touchSize": touchTarget,
    "--_thumbWidth": spacing("medium"),
    "--_thumbHeight": spacing("medium"),
    "--_trackWidth": "calc(var(--_thumbHeight) * 1.7)",
    "--_trackHeight": "calc(var(--_thumbHeight) * 0.7)",
    "--_edgePull":
      "calc((max(var(--_thumbHeight), var(--_trackHeight)) - var(--_touchSize)) / 2)",
    "--_defaultPull": switchPullIn,
    width: "calc(var(--_trackWidth) + var(--_touchSize) - var(--_trackHeight))",
    height: "var(--_touchSize)",
    padding: "calc((var(--_touchSize) - var(--_trackHeight)) / 2)",
    [`.${formControlLabelClasses.labelPlacementEnd}:has(&)`]: {
      "--_labelMarginLeft": switchPullIn
    },
    [`.${formControlLabelClasses.labelPlacementStart}:has(&)`]: {
      "--_labelMarginRight": switchPullIn
    },
    marginLeft: "var(--_switchMarginLeft, 0px)",
    marginRight: "var(--_switchMarginRight, 0px)",
    [`.${formControlLabelClasses.labelPlacementEnd} &`]: {
      "--_switchMarginLeft": "calc(var(--_edgePull) - var(--_defaultPull))"
    },
    [`.${formControlLabelClasses.labelPlacementStart} &`]: {
      "--_switchMarginRight": "calc(var(--_edgePull) - var(--_defaultPull))"
    },
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          "--_touchSize": smallTargetBox,
          "--_thumbWidth": `calc(${spacing("medium")} - 4px)`,
          "--_thumbHeight": `calc(${spacing("medium")} - 4px)`,
          "--_defaultPull": switchSmallPullIn,
          [`.${formControlLabelClasses.labelPlacementEnd}:has(&)`]: {
            "--_labelMarginLeft": switchSmallPullIn
          },
          [`.${formControlLabelClasses.labelPlacementStart}:has(&)`]: {
            "--_labelMarginRight": switchSmallPullIn
          },
          [`& .${switchClasses.thumb}`]: {
            width: "var(--_thumbWidth)",
            height: "var(--_thumbHeight)"
          },
          [`& .${switchClasses.switchBase}`]: {
            padding: switchThumbPadding,
            [`&.${switchClasses.checked}`]: {
              transform: switchCheckedTransform
            }
          }
        }
      },
      {
        props: {
          edge: "start"
        },
        style: {
          marginLeft: "var(--_edgePull)"
        }
      },
      {
        props: {
          edge: "end"
        },
        style: {
          marginRight: "var(--_edgePull)"
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiSwitch", "switchBase", {
    padding: switchThumbPadding,
    borderRadius: "var(--_touchSize)",
    [`&.${switchClasses.checked}`]: {
      transform: switchCheckedTransform
    }
  });
  mui_density_slot(enhanced.components, "MuiSwitch", "thumb", {
    width: "var(--_thumbWidth)",
    height: "var(--_thumbHeight)",
    borderRadius: "var(--_touchSize)"
  });
  mui_density_slot(enhanced.components, "MuiSwitch", "track", {
    borderRadius: "var(--_trackHeight)"
  });
  mui_density_slot(enhanced.components, "MuiAutocomplete", "root", {
    [`& .${outlinedInputClasses.root} .${autocompleteClasses.input}, & .${outlinedInputClasses.root}.${inputBaseClasses.sizeSmall} .${autocompleteClasses.input}`]:
      {
        paddingLeft: "4px"
      },
    [`& .${autocompleteClasses.inputRoot} .${autocompleteClasses.input}.${inputBaseClasses.input}`]:
      {
        paddingBlock: 0
      },
    [`& .${filledInputClasses.root}.${inputBaseClasses.hiddenLabel}.${inputBaseClasses.sizeSmall} .${autocompleteClasses.input}`]:
      {
        paddingBlock: 0
      },
    [`&.${autocompleteClasses.hasPopupIcon} .${autocompleteClasses.inputRoot}, &.${autocompleteClasses.hasClearIcon} .${autocompleteClasses.inputRoot}`]:
      {
        paddingRight: `calc(${smallTargetBox} + 2px + var(--_endOffset, 0px))`
      },
    [`&.${autocompleteClasses.hasPopupIcon}.${autocompleteClasses.hasClearIcon} .${autocompleteClasses.inputRoot}`]:
      {
        paddingRight: `calc(2 * ${smallTargetBox} + var(--_endOffset, 0px))`
      },
    [`& .${outlinedInputClasses.root}, & .${filledInputClasses.root}`]: {
      "--_endOffset": `calc(${spacing("xSmall")} / 2)`,
      [`& .${autocompleteClasses.endAdornment}`]: {
        right: "var(--_endOffset)"
      }
    },
    [`&:has(.${autocompleteClasses.tag})`]: {
      "--_labelContentTop": `min(${inputMediumPadBlock}, ${spacing("xSmall")} / 2)`
    },
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          [`&:has(.${autocompleteClasses.tag})`]: {
            "--_labelContentTop": `min(${inputSmallPadBlock}, (${spacing("small")} - ${spacing("xxSmall")}) / 2)`
          }
        }
      }
    ]
  });
  const rowPad = (pad: string) => `calc(${pad} + (1lh - var(--_tagHeight)) / 2)`;
  const filledLabelled = `:where(.${filledInputClasses.root}:not(.${inputBaseClasses.hiddenLabel}))`;
  mui_density_slot(enhanced.components, "MuiAutocomplete", "inputRoot", {
    gap: "2px",
    "--_tagHeight": miniBox,
    paddingTop: rowPad("var(--_fieldPadTop)"),
    paddingBottom: rowPad("var(--_fieldPadBottom)"),
    paddingLeft: "var(--_fieldPadLeft)",
    [`&:where(.${outlinedInputClasses.root})`]: {
      "--_fieldPadTop": "var(--_outlinedInputPadBlock)",
      "--_fieldPadBottom": "var(--_outlinedInputPadBlock)",
      "--_fieldPadLeft": `calc(${spacing("small")} - 4px)`
    },
    [`&${filledLabelled}`]: {
      "--_fieldPadTop": "var(--_filledInputPadTop)",
      "--_fieldPadBottom": "var(--_filledInputPadBottom)"
    },
    [`&:where(.${filledInputClasses.root})`]: {
      "--_fieldPadLeft": `calc(${spacing("small")} - 4px)`
    },
    [`&:where(.${filledInputClasses.root}.${inputBaseClasses.hiddenLabel})`]: {
      "--_fieldPadTop": inputMediumPadBlock,
      "--_fieldPadBottom": inputMediumPadBlock
    },
    [`&:where(.${inputClasses.root})`]: {
      "--_fieldPadTop": "var(--_inputPadBlock)",
      "--_fieldPadBottom": "var(--_inputPadBlock)",
      "--_fieldPadLeft": "0px"
    },
    [`&.${inputBaseClasses.sizeSmall}`]: {
      "--_tagHeight": tinyBox,
      [`&:where(.${filledInputClasses.root}.${inputBaseClasses.hiddenLabel})`]: {
        "--_fieldPadTop": inputSmallPadBlock,
        "--_fieldPadBottom": inputSmallPadBlock
      },
      ...(!enhanced.modularCssLayers && {
        [`&:where(.${outlinedInputClasses.root})`]: {
          paddingTop: rowPad("var(--_fieldPadTop)"),
          paddingBottom: rowPad("var(--_fieldPadBottom)"),
          paddingLeft: "var(--_fieldPadLeft)"
        },
        [`&${filledLabelled}`]: {
          paddingBottom: rowPad("var(--_fieldPadBottom)")
        }
      })
    },
    ...(!enhanced.modularCssLayers && {
      [`&.${inputBaseClasses.hiddenLabel}:where(.${filledInputClasses.root})`]: {
        paddingTop: rowPad("var(--_fieldPadTop)"),
        paddingBottom: rowPad("var(--_fieldPadBottom)")
      }
    })
  });
  mui_density_slot(enhanced.components, "MuiAutocomplete", "input", {
    height: "var(--_tagHeight)"
  });
  mui_density_slot(enhanced.components, "MuiAutocomplete", "clearIndicator", {
    minWidth: smallTargetBox,
    minHeight: smallTargetBox
  });
  mui_density_slot(enhanced.components, "MuiAutocomplete", "popupIndicator", {
    minWidth: smallTargetBox,
    minHeight: smallTargetBox
  });
  mui_density_slot(enhanced.components, "MuiAutocomplete", "listbox", {
    "--_subheaderInline": spacing("xSmall"),
    [`& .${autocompleteClasses.option}`]: {
      minHeight: touchTarget,
      paddingBlock: spacing("xxSmall"),
      paddingInline: spacing("xSmall")
    }
  });
  mui_density_slot(enhanced.components, "MuiAutocomplete", "groupUl", {
    [`& .${autocompleteClasses.option}`]: {
      paddingLeft: spacing("small")
    }
  });
  mui_density_slot(enhanced.components, "MuiAutocomplete", "tag", {
    margin: 0,
    "--_height": miniBox,
    [`&.${autocompleteClasses.tagSizeSmall}`]: {
      "--_height": tinyBox
    }
  });
  mui_density_slot(enhanced.components, "MuiStep", "root", {
    variants: [
      {
        props: {
          orientation: "horizontal",
          alternativeLabel: false,
          hasConnector: false
        },
        style: {
          paddingLeft: "0px"
        }
      },
      {
        props: {
          orientation: "horizontal",
          alternativeLabel: false,
          last: true
        },
        style: {
          paddingRight: "0px"
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiStepLabel", "root", {
    variants: [
      {
        props: {
          orientation: "vertical"
        },
        style: {
          paddingBlock: "0px"
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiStepLabel", "label", {
    variants: [
      {
        props: {
          orientation: "horizontal",
          alternativeLabel: true
        },
        style: {
          [`&.${stepLabelClasses.alternativeLabel}`]: {
            marginTop: "0px"
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiStepLabel", "iconContainer", {
    padding: "0px",
    justifyContent: "center",
    minWidth: touchTarget,
    minHeight: touchTarget,
    alignItems: "center"
  });
  mui_density_slot(enhanced.components, "MuiStepIcon", "root", {
    fontSize: `calc(${touchTarget} - ${spacing("small")} + 2px)`
  });
  mui_density_slot(enhanced.components, "MuiStepIcon", "text", {
    fontSize: 14
  });
  mui_density_slot(enhanced.components, "MuiStepConnector", "root", {
    variants: [
      {
        props: {
          orientation: "horizontal",
          alternativeLabel: true
        },
        style: {
          top: `calc(${touchTarget} / 2)`
        }
      },
      {
        props: {
          orientation: "vertical",
          alternativeLabel: false
        },
        style: {
          marginLeft: `calc(${touchTarget} / 2)`
        }
      },
      {
        props: {
          orientation: "vertical",
          alternativeLabel: true
        },
        style: {
          marginRight: `calc(${touchTarget} / 2)`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiStepConnector", "line", {
    variants: [
      {
        props: {
          orientation: "vertical"
        },
        style: {
          minHeight: spacing("medium")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiStepContent", "root", {
    variants: [
      {
        props: {
          alternativeLabel: false
        },
        style: {
          marginLeft: `calc(${touchTarget} / 2)`,
          paddingLeft: `calc(${touchTarget} / 2 - ${borderWidth})`
        }
      },
      {
        props: {
          alternativeLabel: true
        },
        style: {
          marginRight: `calc(${touchTarget} / 2)`,
          paddingRight: `calc(${touchTarget} / 2 - ${borderWidth})`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiSnackbarContent", "root", {
    padding: `8px ${spacing("medium")}`,
    gap: spacing("small")
  });
  mui_density_slot(enhanced.components, "MuiSnackbarContent", "message", {
    paddingBlock: spacing("xSmall")
  });
  mui_density_slot(enhanced.components, "MuiSnackbarContent", "action", {
    paddingLeft: 0,
    marginRight: spacing("-xSmall")
  });
  mui_density_slot(enhanced.components, "MuiDialogTitle", "root", {
    // Logical properties instead of a 4-value `padding`: the rtl stylis plugin
    // (cssjanus) cannot swap 4-value shorthands that contain var(), which every
    // value does on a CSS variables theme.
    paddingBlock: spacing("small"),
    paddingInlineStart: spacing("medium"),
    paddingInlineEnd: spacing("small")
  });
  mui_density_slot(enhanced.components, "MuiDialogContent", "root", {
    variants: [
      {
        props: {
          dividers: false
        },
        style: {
          padding: spacing("medium"),
          [`.${dialogTitleClasses.root} + &`]: {
            paddingTop: 0
          }
        }
      },
      {
        props: {
          dividers: true
        },
        style: {
          padding: spacing("medium")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiDialogActions", "root", {
    padding: spacing("medium"),
    variants: [
      {
        props: {
          disableSpacing: false
        },
        style: {
          gap: spacing("small"),
          "& > :not(style) ~ :not(style)": {
            marginLeft: 0
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiDialog", "paper", {
    "--_dialogMargin": spacing("large")
  });
  mui_density_slot(enhanced.components, "MuiList", "root", {
    '&:where([role="menu"], [role="listbox"])': {
      "--_subheaderInline": spacing("xSmall")
    },
    variants: [
      {
        props: ({ ownerState }: any) =>
          !ownerState.disablePadding && !ownerState.subheader,
        style: {
          paddingBlock: 8
        }
      },
      {
        props: ({ ownerState }: any) =>
          !ownerState.disablePadding && !!ownerState.subheader,
        style: {
          paddingBottom: 8
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiListSubheader", "root", {
    fontSize: enhanced.typography?.body2?.fontSize,
    lineHeight: touchTarget
  });
  mui_density_slot(enhanced.components, "MuiListSubheader", "gutters", {
    paddingInline: `var(--_subheaderInline, ${spacing("small")})`
  });
  mui_density_slot(enhanced.components, "MuiListSubheader", "inset", {
    paddingLeft: `calc(${spacing("small")} + ${iconSize} + ${spacing("xSmall")})`
  });
  mui_density_slot(enhanced.components, "MuiListItemButton", "root", {
    gap: spacing("xSmall"),
    paddingBlock: spacing("xxSmall"),
    variants: [
      {
        props: {
          dense: false
        },
        style: {
          minHeight: touchTarget
        }
      },
      {
        props: {
          dense: true
        },
        style: {
          minHeight: smallTargetBox
        }
      },
      {
        props: {
          dense: false,
          disableGutters: false
        },
        style: {
          paddingInline: spacing("small")
        }
      },
      {
        props: {
          dense: true,
          disableGutters: false
        },
        style: {
          paddingInline: spacing("xSmall")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiListItemIcon", "root", {
    minWidth: iconSize
  });
  mui_density_slot(enhanced.components, "MuiListItemAvatar", "root", {
    minWidth: 0,
    variants: [
      {
        props: {
          alignItems: "flex-start"
        },
        style: {
          marginTop: spacing("xSmall")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiListItemText", "root", {
    margin: 0,
    variants: [
      {
        props: {
          inset: true
        },
        style: {
          paddingLeft: `calc(${iconSize} + ${spacing("xSmall")})`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiDivider", "root", {
    variants: [
      {
        props: {
          variant: "inset"
        },
        style: {
          marginLeft: `var(--_insetStart, calc(${spacing("small")} + ${touchTarget} + ${spacing("xSmall")}))`,
          [`*:not(:has(.${listItemAvatarClasses.root})) + &`]: {
            "--_insetStart": `calc(${spacing("small")} + ${iconSize} + ${spacing("xSmall")})`
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiListItem", "root", {
    gap: spacing("xSmall"),
    variants: [
      {
        props: {
          dense: false,
          disablePadding: false
        },
        style: {
          paddingBlock: spacing("xSmall")
        }
      },
      {
        props: {
          dense: true,
          disablePadding: false
        },
        style: {
          paddingBlock: spacing("xxSmall"),
          minHeight: smallTargetBox
        }
      },
      {
        props: {
          dense: false,
          disableGutters: false,
          disablePadding: false
        },
        style: {
          paddingInline: spacing("small")
        }
      },
      {
        props: {
          dense: true,
          disableGutters: false,
          disablePadding: false
        },
        style: {
          paddingInline: spacing("xSmall")
        }
      },
      {
        props: ({ ownerState }: any) =>
          !ownerState.disablePadding && !!ownerState.secondaryAction,
        style: {
          paddingRight: `calc(${touchTarget} + ${spacing("xSmall")})`
        }
      },
      {
        props: ({ ownerState }: any) => !!ownerState.secondaryAction,
        style: {
          [`& > .${listItemButtonClasses.root}`]: {
            paddingRight: `calc(${touchTarget} + ${spacing("xSmall")})`
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiListItemSecondaryAction", "root", {
    variants: [
      {
        props: {
          disableGutters: false
        },
        style: {
          right: spacing("small")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiCardContent", "root", {
    padding: spacing("medium"),
    "&:last-child": {
      paddingBottom: spacing("medium")
    }
  });
  mui_density_slot(enhanced.components, "MuiCardActions", "root", {
    padding: spacing("medium"),
    paddingTop: `var(--_padTop, ${spacing("medium")})`,
    [`.${cardContentClasses.root} + &`]: {
      "--_padTop": 0
    },
    variants: [
      {
        props: {
          disableSpacing: false
        },
        style: {
          gap: spacing("xSmall"),
          "& > :not(style) ~ :not(style)": {
            marginLeft: 0
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiCardHeader", "root", {
    padding: spacing("medium"),
    gap: spacing("small")
  });
  mui_density_slot(enhanced.components, "MuiCardHeader", "avatar", {
    marginRight: 0
  });
  mui_density_slot(enhanced.components, "MuiCardHeader", "action", {
    marginBlock: spacing("-xxSmall"),
    marginRight: spacing("-xSmall")
  });
  mui_density_slot(enhanced.components, "MuiSelect", "select", {
    minHeight: "auto",
    [`.${inputBaseClasses.root}:has(> &)`]: {
      "--_caret": `calc(${iconSize} + ${spacing("small")})`
    },
    [`.${inputBaseClasses.root}:has(> & ~ .${inputAdornmentClasses.root})`]: {
      "--_endAdornment": iconSize
    },
    "&&": {
      paddingRight: "calc(var(--_caret) + var(--_endAdornment, 0px))"
    }
  });
  mui_density_slot(enhanced.components, "MuiSelect", "icon", {
    right: spacing("xSmall")
  });
  mui_density_slot(enhanced.components, "MuiAlert", "root", {
    paddingBlock: spacing("xSmall"),
    paddingInline: spacing("small"),
    gap: spacing("xSmall")
  });
  mui_density_slot(enhanced.components, "MuiAlert", "icon", {
    marginRight: 0,
    paddingBlock: `max(0px, calc((${touchTarget} - 1em) / 2))`,
    fontSize: "1.1lh"
  });
  mui_density_slot(enhanced.components, "MuiAlert", "action", {
    padding: 0,
    marginRight: 0
  });
  mui_density_defaults(enhanced.components, "MuiAlert", {
    slotProps: {
      closeButton: {
        size: "medium"
      }
    }
  });
  mui_density_slot(enhanced.components, "MuiAlert", "message", {
    paddingBlock: `max(0px, calc((${touchTarget} - 1lh) / 2))`
  });
  mui_density_slot(enhanced.components, "MuiTab", "root", {
    minHeight: touchTarget,
    lineHeight: enhanced.typography?.button?.lineHeight,
    paddingBlock: 0,
    paddingInline: spacing("small"),
    gap: spacing("xxSmall"),
    [`& > .${tabClasses.icon}`]: {
      margin: 0
    },
    variants: [
      {
        props: ({ ownerState }: any) =>
          !!ownerState.icon &&
          !!ownerState.label &&
          (ownerState.iconPosition === "top" || ownerState.iconPosition === "bottom"),
        style: {
          minHeight: hugeBox,
          paddingBlock: spacing("xxSmall")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiTabs", "root", {
    minHeight: touchTarget
  });
  mui_density_slot(enhanced.components, "MuiTabScrollButton", "root", {
    variants: [
      {
        props: {
          orientation: "horizontal"
        },
        style: {
          width: touchTarget
        }
      },
      {
        props: {
          orientation: "vertical"
        },
        style: {
          height: touchTarget
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiAvatar", "root", {
    "--_size": touchTarget,
    width: "var(--_size)",
    height: "var(--_size)",
    fontSize: "calc(var(--_size) / 2)"
  });
  mui_density_slot(enhanced.components, "MuiLinearProgress", "root", {
    height: 4
  });
  mui_density_defaults(enhanced.components, "MuiCircularProgress", {
    size: touchTarget
  });
  mui_density_slot(enhanced.components, "MuiSlider", "root", {
    padding: 0,
    "@media (pointer: coarse)": {
      padding: 0
    },
    "--_trackSize": `calc(${spacing("small")} / 4)`,
    variants: [
      {
        props: {
          orientation: "horizontal"
        },
        style: {
          height: touchTarget
        }
      },
      {
        props: {
          orientation: "vertical"
        },
        style: {
          width: touchTarget
        }
      },
      {
        props: {
          size: "small"
        },
        style: {
          "--_trackSize": `calc(${spacing("xSmall")} / 4)`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiSlider", "valueLabel", {
    padding: `${spacing("xxSmall")} ${spacing("xSmall")}`
  });
  mui_density_slot(enhanced.components, "MuiSlider", "markLabel", {
    variants: [
      {
        props: {
          orientation: "horizontal"
        },
        style: {
          top: touchTarget,
          "@media (pointer: coarse)": {
            top: touchTarget
          }
        }
      },
      {
        props: {
          orientation: "vertical"
        },
        style: {
          left: touchTarget,
          "@media (pointer: coarse)": {
            left: touchTarget
          }
        }
      }
    ]
  });
  for (const slot of ["rail", "track"]) {
    mui_density_slot(enhanced.components, "MuiSlider", slot, {
      variants: [
        {
          props: {
            orientation: "horizontal"
          },
          style: {
            height: "var(--_trackSize)"
          }
        },
        {
          props: {
            orientation: "vertical"
          },
          style: {
            width: "var(--_trackSize)"
          }
        }
      ]
    });
  }
  mui_density_slot(enhanced.components, "MuiSlider", "thumb", {
    width: spacing("medium"),
    height: spacing("medium"),
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          width: spacing("small"),
          height: spacing("small")
        }
      }
    ],
    "&::after": {
      width: touchTarget,
      height: touchTarget
    }
  });
  mui_density_slot(enhanced.components, "MuiTableCell", "root", {
    boxSizing: "border-box",
    paddingBlock: spacing("xxSmall"),
    variants: [
      {
        props: {
          size: "medium"
        },
        style: {
          height: tableRowHeight,
          paddingInline: spacing("small")
        }
      },
      {
        props: {
          size: "small"
        },
        style: {
          height: tableRowHeightDense,
          paddingInline: spacing("xSmall"),
          [`&.${tableCellClasses.paddingCheckbox}`]: {
            width: tableRowHeightDense,
            padding: "0 0 0 4px"
          }
        }
      },
      {
        props: {
          padding: "checkbox"
        },
        style: {
          width: tableRowHeight,
          padding: "0 0 0 4px"
        }
      },
      {
        props: {
          variant: "footer"
        },
        style: {
          ...enhanced.typography?.subtitle2
        }
      },
      {
        props: {
          padding: "none"
        },
        style: {
          padding: 0
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiTableSortLabel", "icon", {
    fontSize: `calc(${iconSize} + 2px)`,
    marginInline: spacing("xxSmall")
  });
  mui_density_slot(enhanced.components, "MuiTablePagination", "root", {
    "&:last-child": {
      padding: 0
    },
    [`& .${tablePaginationClasses.select}`]: enhanced.typography?.body2 ?? {}
  });
  mui_density_slot(enhanced.components, "MuiTablePagination", "toolbar", {
    minHeight: hugeBox,
    paddingRight: 2,
    [`${enhanced.breakpoints.up("xs")} and (orientation: landscape)`]: {
      minHeight: hugeBox
    },
    [smUp]: {
      minHeight: hugeBox,
      paddingRight: 2
    }
  });
  const toolbarHeight = `calc(${touchTarget} + 2*${spacing("xSmall")})`;
  const toolbarDenseHeight = `calc(${touchTarget} + 2*${spacing("xxSmall")})`;
  const toolbarRegular = {
    minHeight: toolbarHeight,
    [enhanced.breakpoints.up("xs")]: {
      "@media (orientation: landscape)": {
        minHeight: toolbarDenseHeight
      }
    },
    [smUp]: {
      minHeight: toolbarHeight
    }
  };
  enhanced.mixins = {
    ...enhanced.mixins,
    toolbar: {
      ...enhanced.mixins.toolbar,
      ...toolbarRegular
    }
  };
  mui_density_slot(enhanced.components, "MuiToolbar", "root", {
    variants: [
      {
        props: {
          disableGutters: false
        },
        style: {
          paddingInline: spacing("medium"),
          [smUp]: {
            paddingInline: spacing("medium")
          }
        }
      },
      {
        props: {
          variant: "dense"
        },
        style: {
          minHeight: toolbarDenseHeight
        }
      },
      {
        props: {
          variant: "regular"
        },
        style: toolbarRegular
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiFab", "root", {
    minHeight: 0,
    variants: [
      {
        props: {
          variant: "circular",
          size: "small"
        },
        style: {
          width: `calc(${touchTarget} + ${spacing("xxSmall")})`,
          height: `calc(${touchTarget} + ${spacing("xxSmall")})`
        }
      },
      {
        props: {
          variant: "circular",
          size: "medium"
        },
        style: {
          width: `calc(${touchTarget} + ${spacing("xSmall")})`,
          height: `calc(${touchTarget} + ${spacing("xSmall")})`
        }
      },
      {
        props: {
          variant: "circular",
          size: "large"
        },
        style: {
          width: `calc(${touchTarget} + ${spacing("medium")})`,
          height: `calc(${touchTarget} + ${spacing("medium")})`
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiPagination", "ul", {
    gap: spacing("xSmall")
  });
  mui_density_slot(enhanced.components, "MuiPaginationItem", "icon", {
    fontSize: pxToRem(20),
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          fontSize: pxToRem(18)
        }
      },
      {
        props: {
          size: "large"
        },
        style: {
          fontSize: pxToRem(22)
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiPaginationItem", "root", {
    margin: 0,
    paddingBlock: 0,
    paddingInline: spacing("xxSmall"),
    variants: [
      {
        props: {
          shape: "circular"
        },
        style: {
          borderRadius: touchTarget
        }
      },
      {
        props: {
          size: "small"
        },
        style: {
          height: smallBox,
          minWidth: smallBox,
          margin: `max(0px, (${wcagTargetSize} - ${smallBox}) / 2)`,
          [`&:not(.${paginationItemClasses.ellipsis})::before`]: {
            content: '""',
            position: "absolute",
            top: "50%",
            left: "50%",
            width: `max(100%, ${wcagTargetSize})`,
            height: `max(100%, ${wcagTargetSize})`,
            transform: "translate(-50%, -50%)"
          }
        }
      },
      {
        props: {
          size: "medium"
        },
        style: {
          height: touchTarget,
          minWidth: touchTarget
        }
      },
      {
        props: {
          size: "large"
        },
        style: {
          height: largeBox,
          minWidth: largeBox
        }
      },
      {
        props: ({ ownerState }: any) =>
          ownerState.type === "start-ellipsis" || ownerState.type === "end-ellipsis",
        style: {
          height: "auto"
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiBottomNavigation", "root", {
    height: spacing("xxLarge")
  });
  mui_density_slot(enhanced.components, "MuiBottomNavigationAction", "root", {
    gap: spacing("xxSmall"),
    paddingInline: spacing("small"),
    variants: [
      {
        props: ({ ownerState }: any) =>
          !ownerState.showLabel && !ownerState.selected && Boolean(ownerState.label),
        style: {
          paddingTop: spacing("medium")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiBadge", "badge", {
    borderRadius: 99,
    variants: [
      {
        props: {
          variant: "standard"
        },
        style: {
          height: "auto",
          lineHeight: 4 / 3,
          minWidth: `calc(1lh + 2*${spacing("xxSmall")})`,
          paddingBlock: spacing("xxSmall"),
          paddingInline: spacing("xSmall")
        }
      },
      {
        props: {
          variant: "dot"
        },
        style: {
          height: spacing("small"),
          minWidth: spacing("small")
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiChip", "root", {
    "--_childSize": `calc(var(--_height) - ${spacing("xSmall")})`,
    "--_offset": `calc(var(--_height)/2 - var(--_childSize)/2 - var(--_paddingInline))`,
    height: "var(--_height)",
    paddingInline: "var(--_paddingInline)",
    borderRadius: "var(--_height)",
    ...enhanced.typography?.body1,
    "--_height": touchTarget,
    "--_paddingInline": spacing("small"),
    gap: spacing("xSmall"),
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          "--_height": smallBox,
          "--_paddingInline": spacing("xSmall"),
          gap: spacing("xxSmall"),
          ...enhanced.typography?.body2
        }
      },
      {
        props: {
          size: "small",
          clickable: true
        },
        style: {
          marginBlock: `max(0px, (${wcagTargetSize} - var(--_height)) / 2)`,
          "&::before": {
            content: '""',
            position: "absolute",
            top: "50%",
            insetInline: 0,
            height: `max(100%, ${wcagTargetSize})`,
            transform: "translateY(-50%)"
          }
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiChip", "label", {
    paddingInline: 0
  });
  mui_density_slot(enhanced.components, "MuiChip", "avatar", {
    margin: 0,
    width: "var(--_childSize)",
    height: "var(--_childSize)",
    marginLeft: "var(--_offset)",
    fontSize: pxToRem(12),
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          fontSize: pxToRem(10)
        }
      }
    ]
  });
  mui_density_slot(enhanced.components, "MuiChip", "icon", {
    margin: 0,
    fontSize: iconSize,
    variants: [
      {
        props: {
          size: "small"
        },
        style: {
          fontSize: iconSmall
        }
      }
    ]
  });
}
