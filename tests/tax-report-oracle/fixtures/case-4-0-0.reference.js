[{metadata:{"id": "historical_chart_1", "theme": "light", "width": "1100px", "height": "500px"},option:{
    "animation": true,
    "animationThreshold": 2000,
    "animationDuration": 1000,
    "animationEasing": "cubicOut",
    "animationDelay": 0,
    "animationDurationUpdate": 300,
    "animationEasingUpdate": "cubicOut",
    "animationDelayUpdate": 0,
    "aria": {
        "enabled": false
    },
    "color": [],
    "series": [
        {
            "type": "bar",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                100.0,
                65.0
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barMaxWidth": 45,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "distance": 2,
                "margin": 8,
                "fontSize": 14,
                "fontWeight": "bold",
                "formatter": function(params) {return '\u4e0a\u671f\n' + params.value.toLocaleString() + '\u4e07';},
                "valueAnimation": false
            },
            "itemStyle": {
                "color": "#EE6666"
            }
        },
        {
            "type": "bar",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                120.0,
                72.0
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barMaxWidth": 45,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "distance": 2,
                "margin": 8,
                "fontSize": 14,
                "fontWeight": "bold",
                "formatter": function(params) {return '\u672c\u671f\n' + params.value.toLocaleString() + '\u4e07';},
                "valueAnimation": false
            },
            "itemStyle": {
                "color": "#D14A61"
            }
        },
        {
            "type": "line",
            "name": "\u672c\u671f",
            "connectNulls": false,
            "xAxisIndex": 1,
            "yAxisIndex": 1,
            "symbolSize": 4,
            "showSymbol": true,
            "smooth": true,
            "clip": true,
            "step": false,
            "stackStrategy": "samesign",
            "data": [
                [
                    "\u9500\u552e\u8d39\u7528",
                    9.0
                ],
                [
                    "\u7ba1\u7406\u8d39\u7528",
                    11.0
                ],
                [
                    "\u8d22\u52a1\u8d39\u7528",
                    1.2
                ],
                [
                    "\u7814\u53d1\u8d39\u7528",
                    6.0
                ]
            ],
            "hoverAnimation": true,
            "label": {
                "show": true,
                "position": "top",
                "distance": 3,
                "margin": 8,
                "fontSize": 13,
                "fontWeight": "bold",
                "formatter": function(params) {return '\u672c\u671f\n' + params.value + '\u4e07';},
                "valueAnimation": false
            },
            "logBase": 10,
            "seriesLayoutBy": "column",
            "lineStyle": {
                "show": true,
                "width": 3.5,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            },
            "areaStyle": {
                "opacity": 0
            },
            "zlevel": 0,
            "z": 0
        },
        {
            "type": "line",
            "name": "\u4e0a\u671f",
            "connectNulls": false,
            "xAxisIndex": 1,
            "yAxisIndex": 1,
            "symbolSize": 4,
            "showSymbol": true,
            "smooth": true,
            "clip": true,
            "step": false,
            "stackStrategy": "samesign",
            "data": [
                [
                    "\u9500\u552e\u8d39\u7528",
                    8.0
                ],
                [
                    "\u7ba1\u7406\u8d39\u7528",
                    10.0
                ],
                [
                    "\u8d22\u52a1\u8d39\u7528",
                    1.4
                ],
                [
                    "\u7814\u53d1\u8d39\u7528",
                    4.5
                ]
            ],
            "hoverAnimation": true,
            "label": {
                "show": true,
                "position": "bottom",
                "distance": 3,
                "margin": 8,
                "fontSize": 13,
                "fontWeight": "bold",
                "formatter": function(params) {return '\u4e0a\u671f\n' + params.value + '\u4e07';},
                "valueAnimation": false
            },
            "logBase": 10,
            "seriesLayoutBy": "column",
            "lineStyle": {
                "show": true,
                "width": 3.5,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            },
            "areaStyle": {
                "opacity": 0
            },
            "zlevel": 0,
            "z": 0
        }
    ],
    "legend": [
        {
            "data": [
                "",
                ""
            ],
            "selected": {},
            "show": true,
            "left": "35%",
            "top": "3%",
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        },
        {
            "data": [
                "\u672c\u671f",
                "\u4e0a\u671f"
            ],
            "selected": {},
            "show": true,
            "left": "67%",
            "top": "7%",
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        }
    ],
    "tooltip": {
        "show": true,
        "trigger": "item",
        "triggerOn": "mousemove|click",
        "axisPointer": {
            "type": "line"
        },
        "showContent": true,
        "alwaysShowContent": false,
        "showDelay": 0,
        "hideDelay": 100,
        "enterable": false,
        "confine": false,
        "appendToBody": false,
        "transitionDuration": 0.4,
        "textStyle": {
            "fontSize": 14
        },
        "borderWidth": 0,
        "padding": 5,
        "order": "seriesAsc"
    },
    "xAxis": [
        {
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 0,
            "axisLabel": {
                "show": true,
                "margin": 8,
                "valueAnimation": false
            },
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0,
            "data": [
                "\u8425\u4e1a\u6536\u5165",
                "\u8425\u4e1a\u6210\u672c"
            ]
        },
        {
            "name": "\u9879\u76ee",
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 1,
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0,
            "data": [
                "\u9500\u552e\u8d39\u7528",
                "\u7ba1\u7406\u8d39\u7528",
                "\u8d22\u52a1\u8d39\u7528",
                "\u7814\u53d1\u8d39\u7528"
            ]
        }
    ],
    "yAxis": [
        {
            "name": "\u91d1\u989d(\u4e07\u5143)",
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 0,
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0
        },
        {
            "type": "value",
            "name": "\u91d1\u989d\uff08\u4e07\u5143\uff09",
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 1,
            "axisLabel": {
                "show": true,
                "margin": 8,
                "formatter": "{value}",
                "valueAnimation": false
            },
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0
        }
    ],
    "title": [
        {
            "show": true,
            "text": "\u6536\u5165\u6210\u672c\u76f8\u5173\u6570\u636e",
            "target": "blank",
            "subtarget": "blank",
            "left": "18%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        },
        {
            "show": true,
            "text": "\u76f8\u5173\u8d39\u7528\u652f\u51fa\u6c47\u603b",
            "target": "blank",
            "subtarget": "blank",
            "left": "67%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        }
    ],
    "toolbox": {
        "show": false,
        "orient": "horizontal",
        "itemSize": 15,
        "itemGap": 10,
        "left": "80%",
        "feature": {
            "saveAsImage": {
                "type": "png",
                "backgroundColor": "auto",
                "connectedBackgroundColor": "#fff",
                "show": true,
                "title": "\u4fdd\u5b58\u4e3a\u56fe\u7247",
                "pixelRatio": 1
            },
            "restore": {
                "show": true,
                "title": "\u8fd8\u539f"
            },
            "dataView": {
                "show": true,
                "title": "\u6570\u636e\u89c6\u56fe",
                "readOnly": false,
                "lang": [
                    "\u6570\u636e\u89c6\u56fe",
                    "\u5173\u95ed",
                    "\u5237\u65b0"
                ],
                "backgroundColor": "#fff",
                "textareaColor": "#fff",
                "textareaBorderColor": "#333",
                "textColor": "#000",
                "buttonColor": "#c23531",
                "buttonTextColor": "#fff"
            },
            "dataZoom": {
                "show": true,
                "title": {
                    "zoom": "\u533a\u57df\u7f29\u653e",
                    "back": "\u533a\u57df\u7f29\u653e\u8fd8\u539f"
                },
                "icon": {},
                "filterMode": "filter"
            },
            "magicType": {
                "show": true,
                "type": [
                    "line",
                    "bar",
                    "stack",
                    "tiled"
                ],
                "title": {
                    "line": "\u5207\u6362\u4e3a\u6298\u7ebf\u56fe",
                    "bar": "\u5207\u6362\u4e3a\u67f1\u72b6\u56fe",
                    "stack": "\u5207\u6362\u4e3a\u5806\u53e0",
                    "tiled": "\u5207\u6362\u4e3a\u5e73\u94fa"
                },
                "icon": {}
            }
        }
    },
    "grid": [
        {
            "show": false,
            "zlevel": 0,
            "z": 2,
            "left": "5%",
            "right": "55%",
            "bottom": "8%",
            "containLabel": false,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderWidth": 1,
            "shadowOffsetX": 0,
            "shadowOffsetY": 0
        },
        {
            "show": false,
            "zlevel": 0,
            "z": 2,
            "left": "54%",
            "top": "12%",
            "right": "5%",
            "bottom": "8%",
            "containLabel": false,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderWidth": 1,
            "shadowOffsetX": 0,
            "shadowOffsetY": 0
        }
    ]
}},{metadata:{"id": "historical_chart_2", "theme": "light", "width": "1100px", "height": "500px"},option:{
    "animation": true,
    "animationThreshold": 2000,
    "animationDuration": 1000,
    "animationEasing": "cubicOut",
    "animationDelay": 0,
    "animationDurationUpdate": 300,
    "animationEasingUpdate": "cubicOut",
    "animationDelayUpdate": 0,
    "aria": {
        "enabled": false
    },
    "color": [],
    "series": [
        {
            "type": "bar",
            "name": "\u6bdb\u5229\u7387",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                40.0,
                null,
                null,
                null
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stack": "stack",
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barWidth": 25,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "margin": 8,
                "formatter": "{c}%",
                "valueAnimation": false
            },
            "markArea": {
                "silent": false,
                "label": {
                    "show": true,
                    "margin": 8,
                    "valueAnimation": false
                },
                "data": [
                    [
                        {
                            "name": "15.0%  ~  40.0%",
                            "xAxis": 0,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 0,
                            "yAxis": 40.0
                        }
                    ],
                    [
                        {
                            "name": "2.0%  ~  3.0%",
                            "xAxis": 1,
                            "yAxis": 2.0
                        },
                        {
                            "xAxis": 1,
                            "yAxis": 3.0
                        }
                    ],
                    [
                        {
                            "name": "1.0%  ~  2.0%",
                            "xAxis": 2,
                            "yAxis": 1.0
                        },
                        {
                            "xAxis": 2,
                            "yAxis": 2.0
                        }
                    ],
                    [
                        {
                            "name": "15.0%  ~  35.0%",
                            "xAxis": 3,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 3,
                            "yAxis": 35.0
                        }
                    ]
                ],
                "itemStyle": {
                    "color": "#F5AF1C",
                    "opacity": 0.1
                }
            },
            "itemStyle": {
                "color": "rgba(75, 177, 106, 0.7)"
            },
            "rippleEffect": {
                "show": true,
                "brushType": "stroke",
                "scale": 2.5,
                "period": 4
            }
        },
        {
            "type": "bar",
            "name": "\u589e\u503c\u7a0e\u7a0e\u8d1f\u7387",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                null,
                0.0,
                null,
                null
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stack": "stack",
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barWidth": 25,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "margin": 8,
                "formatter": "{c}%",
                "valueAnimation": false
            },
            "markArea": {
                "silent": false,
                "label": {
                    "show": true,
                    "margin": 8,
                    "valueAnimation": false
                },
                "data": [
                    [
                        {
                            "name": "15.0%  ~  40.0%",
                            "xAxis": 0,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 0,
                            "yAxis": 40.0
                        }
                    ],
                    [
                        {
                            "name": "2.0%  ~  3.0%",
                            "xAxis": 1,
                            "yAxis": 2.0
                        },
                        {
                            "xAxis": 1,
                            "yAxis": 3.0
                        }
                    ],
                    [
                        {
                            "name": "1.0%  ~  2.0%",
                            "xAxis": 2,
                            "yAxis": 1.0
                        },
                        {
                            "xAxis": 2,
                            "yAxis": 2.0
                        }
                    ],
                    [
                        {
                            "name": "15.0%  ~  35.0%",
                            "xAxis": 3,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 3,
                            "yAxis": 35.0
                        }
                    ]
                ],
                "itemStyle": {
                    "color": "#F5AF1C",
                    "opacity": 0.1
                }
            },
            "itemStyle": {
                "color": "rgba(243, 57, 71, 0.7)"
            },
            "rippleEffect": {
                "show": true,
                "brushType": "stroke",
                "scale": 2.5,
                "period": 4
            }
        },
        {
            "type": "bar",
            "name": "\u6240\u5f97\u7a0e\u7a0e\u8d1f\u7387",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                null,
                null,
                2.67,
                null
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stack": "stack",
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barWidth": 25,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "margin": 8,
                "formatter": "{c}%",
                "valueAnimation": false
            },
            "markArea": {
                "silent": false,
                "label": {
                    "show": true,
                    "margin": 8,
                    "valueAnimation": false
                },
                "data": [
                    [
                        {
                            "name": "15.0%  ~  40.0%",
                            "xAxis": 0,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 0,
                            "yAxis": 40.0
                        }
                    ],
                    [
                        {
                            "name": "2.0%  ~  3.0%",
                            "xAxis": 1,
                            "yAxis": 2.0
                        },
                        {
                            "xAxis": 1,
                            "yAxis": 3.0
                        }
                    ],
                    [
                        {
                            "name": "1.0%  ~  2.0%",
                            "xAxis": 2,
                            "yAxis": 1.0
                        },
                        {
                            "xAxis": 2,
                            "yAxis": 2.0
                        }
                    ],
                    [
                        {
                            "name": "15.0%  ~  35.0%",
                            "xAxis": 3,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 3,
                            "yAxis": 35.0
                        }
                    ]
                ],
                "itemStyle": {
                    "color": "#F5AF1C",
                    "opacity": 0.1
                }
            },
            "itemStyle": {
                "color": "rgba(243, 57, 71, 0.7)"
            },
            "rippleEffect": {
                "show": true,
                "brushType": "stroke",
                "scale": 2.5,
                "period": 4
            }
        },
        {
            "type": "bar",
            "name": "\u8d39\u7528\u7387",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                null,
                null,
                null,
                17.67
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stack": "stack",
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barWidth": 25,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "margin": 8,
                "formatter": "{c}%",
                "valueAnimation": false
            },
            "markArea": {
                "silent": false,
                "label": {
                    "show": true,
                    "margin": 8,
                    "valueAnimation": false
                },
                "data": [
                    [
                        {
                            "name": "15.0%  ~  40.0%",
                            "xAxis": 0,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 0,
                            "yAxis": 40.0
                        }
                    ],
                    [
                        {
                            "name": "2.0%  ~  3.0%",
                            "xAxis": 1,
                            "yAxis": 2.0
                        },
                        {
                            "xAxis": 1,
                            "yAxis": 3.0
                        }
                    ],
                    [
                        {
                            "name": "1.0%  ~  2.0%",
                            "xAxis": 2,
                            "yAxis": 1.0
                        },
                        {
                            "xAxis": 2,
                            "yAxis": 2.0
                        }
                    ],
                    [
                        {
                            "name": "15.0%  ~  35.0%",
                            "xAxis": 3,
                            "yAxis": 15.0
                        },
                        {
                            "xAxis": 3,
                            "yAxis": 35.0
                        }
                    ]
                ],
                "itemStyle": {
                    "color": "#F5AF1C",
                    "opacity": 0.1
                }
            },
            "itemStyle": {
                "color": "rgba(75, 177, 106, 0.7)"
            },
            "rippleEffect": {
                "show": true,
                "brushType": "stroke",
                "scale": 2.5,
                "period": 4
            }
        },
        {
            "type": "pie",
            "colorBy": "data",
            "legendHoverLink": true,
            "selectedMode": false,
            "selectedOffset": 10,
            "clockwise": true,
            "startAngle": 90,
            "minAngle": 0,
            "minShowLabelAngle": 0,
            "avoidLabelOverlap": true,
            "stillShowZeroSum": true,
            "percentPrecision": 2,
            "showEmptyCircle": true,
            "emptyCircleStyle": {
                "color": "lightgray",
                "borderColor": "#000",
                "borderWidth": 0,
                "borderType": "solid",
                "borderDashOffset": 0,
                "borderCap": "butt",
                "borderJoin": "bevel",
                "borderMiterLimit": 10,
                "opacity": 1
            },
            "data": [
                {
                    "name": "\u8425\u4e1a\u6536\u5165",
                    "value": 120.0
                },
                {
                    "name": "\u8425\u4e1a\u6210\u672c",
                    "value": 72.0
                },
                {
                    "name": "\u57ce\u5e02\u7ef4\u62a4\u5efa\u8bbe\u7a0e",
                    "value": 0.0
                },
                {
                    "name": "\u6240\u5f97\u7a0e\u8d39\u7528",
                    "value": 3.2
                },
                {
                    "name": "\u671f\u95f4\u8d39\u7528",
                    "value": 21.2
                }
            ],
            "radius": [
                "28%",
                "50%"
            ],
            "center": [
                "75%",
                "62%"
            ],
            "label": {
                "show": true,
                "margin": 8,
                "fontSize": 14,
                "formatter": "{b}\n{c}\u4e07\u5143",
                "valueAnimation": false
            },
            "labelLine": {
                "show": true,
                "showAbove": false,
                "length": 15,
                "length2": 15,
                "smooth": false,
                "minTurnAngle": 90,
                "maxSurfaceAngle": 90
            },
            "itemStyle": {
                "color": function(params) {var colorList = ['#EA50F0', '#CA8622', '#40B27D', '#008000', '#6D8346'];return colorList[params.dataIndex];}
            },
            "rippleEffect": {
                "show": true,
                "brushType": "stroke",
                "scale": 2.5,
                "period": 4
            },
            "avoid_label_overlap": false,
            "xAxisIndex": 1,
            "yAxisIndex": 1
        }
    ],
    "legend": [
        {
            "data": [
                "\u6bdb\u5229\u7387",
                "\u589e\u503c\u7a0e\u7a0e\u8d1f\u7387",
                "\u6240\u5f97\u7a0e\u7a0e\u8d1f\u7387",
                "\u8d39\u7528\u7387"
            ],
            "selected": {},
            "show": false,
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        },
        {
            "data": [
                "\u8425\u4e1a\u6536\u5165",
                "\u8425\u4e1a\u6210\u672c",
                "\u57ce\u5e02\u7ef4\u62a4\u5efa\u8bbe\u7a0e",
                "\u6240\u5f97\u7a0e\u8d39\u7528",
                "\u671f\u95f4\u8d39\u7528"
            ],
            "selected": {},
            "show": true,
            "left": "52%",
            "top": "12%",
            "orient": "vertical",
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        }
    ],
    "tooltip": {
        "show": true,
        "trigger": "item",
        "triggerOn": "mousemove|click",
        "axisPointer": {
            "type": "line"
        },
        "showContent": true,
        "alwaysShowContent": false,
        "showDelay": 0,
        "hideDelay": 100,
        "enterable": false,
        "confine": false,
        "appendToBody": false,
        "transitionDuration": 0.4,
        "textStyle": {
            "fontSize": 14
        },
        "borderWidth": 0,
        "padding": 5,
        "order": "seriesAsc"
    },
    "xAxis": [
        {
            "type": "category",
            "name": "\u6307\u6807",
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 0,
            "axisLabel": {
                "show": true,
                "margin": 8,
                "fontWeight": "bold",
                "valueAnimation": false
            },
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0,
            "data": [
                "\u6bdb\u5229\u7387",
                "\u589e\u503c\u7a0e\u7a0e\u8d1f\u7387",
                "\u6240\u5f97\u7a0e\u7a0e\u8d1f\u7387",
                "\u8d39\u7528\u7387"
            ]
        }
    ],
    "yAxis": [
        {
            "type": "value",
            "name": "\u6570\u503c(%)",
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 0,
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "min": 0,
            "max": 50,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0
        }
    ],
    "title": [
        {
            "show": true,
            "text": "\u8d22\u52a1\u6307\u6807\u5206\u6790(\u9ec4\u8272\u4e3a\u5408\u7406\u533a\u95f4\u8303\u56f4)",
            "target": "blank",
            "subtarget": "blank",
            "left": "11%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        },
        {
            "show": true,
            "text": "\u5173\u952e\u8d22\u52a1\u6570\u636e",
            "target": "blank",
            "subtarget": "blank",
            "left": "69%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        }
    ],
    "graphic": [
        {
            "type": "text",
            "$action": "merge",
            "rotation": 0,
            "left": "10%",
            "top": "90%",
            "bounding": "all",
            "z": 100,
            "zlevel": 0,
            "silent": false,
            "invisible": false,
            "ignore": false,
            "cursor": "pointer",
            "draggable": false,
            "progressive": false,
            "width": 0,
            "height": 0,
            "style": {
                "x": 0,
                "y": 0,
                "font": "12px Microsoft YaHei",
                "fontSize": 0,
                "textAlign": "left",
                "fill": "#666",
                "line_width": 0
            }
        }
    ],
    "grid": [
        {
            "show": false,
            "zlevel": 0,
            "z": 2,
            "left": "5%",
            "right": "55%",
            "containLabel": false,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderWidth": 1,
            "shadowOffsetX": 0,
            "shadowOffsetY": 0
        },
        {
            "show": false,
            "zlevel": 0,
            "z": 2,
            "left": "50%",
            "top": "15%",
            "right": "0%",
            "bottom": "0%",
            "containLabel": false,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderWidth": 1,
            "shadowOffsetX": 0,
            "shadowOffsetY": 0
        }
    ]
}},{metadata:{"id": "historical_chart_3", "theme": "light", "width": "1100px", "height": "500px"},option:{
    "animation": true,
    "animationThreshold": 2000,
    "animationDuration": 1000,
    "animationEasing": "cubicOut",
    "animationDelay": 0,
    "animationDurationUpdate": 300,
    "animationEasingUpdate": "cubicOut",
    "animationDelayUpdate": 0,
    "aria": {
        "enabled": false
    },
    "series": [
        {
            "type": "bar3D",
            "data": [
                [
                    0,
                    0,
                    7.2
                ],
                [
                    0,
                    1,
                    8.0
                ],
                [
                    1,
                    0,
                    26.0
                ],
                [
                    1,
                    1,
                    28.0
                ],
                [
                    2,
                    0,
                    2.5
                ],
                [
                    2,
                    1,
                    3.0
                ]
            ],
            "label": {
                "show": true,
                "position": "top",
                "color": "#333",
                "margin": 8,
                "fontSize": 14,
                "formatter": function(params) {var asset_category = ['\u5b58\u8d27', '\u56fa\u5b9a\u8d44\u4ea7', '\u65e0\u5f62\u8d44\u4ea7'][params.data[0]]; var period = ['\u671f\u672b\u91d1\u989d', '\u671f\u521d\u91d1\u989d'][params.data[1]];                    return asset_category + '\n' + period + '\n' + params.data[2] + '\u4e07';},
                "valueAnimation": false
            },
            "grid3DIndex": 0,
            "itemStyle": {
                "borderColor": "rgba(255, 255, 255, 1)",
                "borderWidth": 0.0,
                "opacity": 1
            }
        }
    ],
    "legend": [
        {
            "data": [
                ""
            ],
            "selected": {},
            "show": true,
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        }
    ],
    "tooltip": {
        "show": true,
        "trigger": "item",
        "triggerOn": "mousemove|click",
        "axisPointer": {
            "type": "line"
        },
        "showContent": true,
        "alwaysShowContent": false,
        "showDelay": 0,
        "hideDelay": 100,
        "enterable": false,
        "confine": false,
        "appendToBody": false,
        "transitionDuration": 0.4,
        "formatter": function(params) {var asset_category = ['\u5b58\u8d27', '\u56fa\u5b9a\u8d44\u4ea7', '\u65e0\u5f62\u8d44\u4ea7'][params.data[0]]; var period = ['\u671f\u672b\u91d1\u989d', '\u671f\u521d\u91d1\u989d'][params.data[1]];                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '\u4e07';},
        "textStyle": {
            "fontSize": 14
        },
        "borderWidth": 0,
        "padding": 5,
        "order": "seriesAsc"
    },
    "xAxis3D": {
        "data": [
            "\u5b58\u8d27",
            "\u56fa\u5b9a\u8d44\u4ea7",
            "\u65e0\u5f62\u8d44\u4ea7"
        ],
        "show": true,
        "scale": false,
        "grid3DIndex": 0,
        "nameGap": 20,
        "logBase": 10,
        "type": "category",
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        }
    },
    "yAxis3D": {
        "data": [
            "\u671f\u672b\u91d1\u989d",
            "\u671f\u521d\u91d1\u989d"
        ],
        "show": true,
        "scale": false,
        "grid3DIndex": 0,
        "nameGap": 20,
        "logBase": 10,
        "type": "category",
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        }
    },
    "zAxis3D": {
        "show": true,
        "scale": false,
        "grid3DIndex": 0,
        "nameGap": 20,
        "logBase": 10,
        "type": "value",
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        }
    },
    "grid3D": {
        "boxWidth": 150,
        "boxHeight": 70,
        "boxDepth": 150,
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        },
        "environment": "auto",
        "viewControl": {
            "autoRotate": false,
            "autoRotateSpeed": 10,
            "rotateSensitivity": 1,
            "alpha": 20,
            "beta": 40,
            "minAlpha": -90,
            "maxAlpha": 90
        },
        "zlevel": -10,
        "left": "auto",
        "top": "auto",
        "right": "auto",
        "bottom": "auto"
    },
    "title": [
        {
            "show": true,
            "text": "\u8d44\u4ea7\u671f\u521d\u671f\u672b\u5bf9\u6bd4\u60c5\u51b5",
            "target": "blank",
            "subtarget": "blank",
            "left": "42%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        }
    ],
    "toolbox": {
        "show": false,
        "orient": "horizontal",
        "itemSize": 15,
        "itemGap": 10,
        "left": "80%",
        "feature": {
            "saveAsImage": {
                "type": "png",
                "backgroundColor": "auto",
                "connectedBackgroundColor": "#fff",
                "show": true,
                "title": "\u4fdd\u5b58\u4e3a\u56fe\u7247",
                "pixelRatio": 1
            },
            "restore": {
                "show": true,
                "title": "\u8fd8\u539f"
            },
            "dataView": {
                "show": true,
                "title": "\u6570\u636e\u89c6\u56fe",
                "readOnly": false,
                "lang": [
                    "\u6570\u636e\u89c6\u56fe",
                    "\u5173\u95ed",
                    "\u5237\u65b0"
                ],
                "backgroundColor": "#fff",
                "textareaColor": "#fff",
                "textareaBorderColor": "#333",
                "textColor": "#000",
                "buttonColor": "#c23531",
                "buttonTextColor": "#fff"
            },
            "dataZoom": {
                "show": true,
                "title": {
                    "zoom": "\u533a\u57df\u7f29\u653e",
                    "back": "\u533a\u57df\u7f29\u653e\u8fd8\u539f"
                },
                "icon": {},
                "filterMode": "filter"
            },
            "magicType": {
                "show": true,
                "type": [
                    "line",
                    "bar",
                    "stack",
                    "tiled"
                ],
                "title": {
                    "line": "\u5207\u6362\u4e3a\u6298\u7ebf\u56fe",
                    "bar": "\u5207\u6362\u4e3a\u67f1\u72b6\u56fe",
                    "stack": "\u5207\u6362\u4e3a\u5806\u53e0",
                    "tiled": "\u5207\u6362\u4e3a\u5e73\u94fa"
                },
                "icon": {}
            }
        }
    },
    "visualMap": {
        "show": true,
        "type": "continuous",
        "min": 0,
        "max": 100,
        "inRange": {
            "color": [
                "#313695",
                "#4575b4",
                "#74add1",
                "#abd9e9",
                "#e0f3f8",
                "#ffffbf",
                "#fee090",
                "#fdae61",
                "#f46d43",
                "#d73027",
                "#a50026"
            ]
        },
        "calculable": true,
        "inverse": false,
        "splitNumber": 5,
        "hoverLink": true,
        "orient": "vertical",
        "padding": 5,
        "showLabel": true,
        "itemWidth": 20,
        "itemHeight": 140,
        "borderWidth": 0
    }
}},{metadata:{"id": "historical_chart_4", "theme": "light", "width": "1100px", "height": "500px"},option:{
    "animation": true,
    "animationThreshold": 2000,
    "animationDuration": 1000,
    "animationEasing": "cubicOut",
    "animationDelay": 0,
    "animationDurationUpdate": 300,
    "animationEasingUpdate": "cubicOut",
    "animationDelayUpdate": 0,
    "aria": {
        "enabled": false
    },
    "color": [],
    "series": [
        {
            "type": "bar",
            "name": "\u671f\u521d",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                1.8
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barMaxWidth": 45,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "distance": 2,
                "margin": 8,
                "fontSize": 13,
                "fontWeight": "bold",
                "formatter": function(params) {return params.value.toLocaleString() + '\u4e07';},
                "valueAnimation": false
            },
            "itemStyle": {
                "color": "#749F83"
            }
        },
        {
            "type": "bar",
            "name": "\u671f\u672b",
            "xAxisIndex": 0,
            "yAxisIndex": 0,
            "legendHoverLink": true,
            "data": [
                2.1
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barMaxWidth": 45,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "distance": 2,
                "margin": 8,
                "fontSize": 13,
                "fontWeight": "bold",
                "formatter": function(params) {return params.value.toLocaleString() + '\u4e07';},
                "valueAnimation": false
            },
            "itemStyle": {
                "color": "#EE6666"
            }
        },
        {
            "type": "bar",
            "name": "\u4e0a\u671f",
            "xAxisIndex": 1,
            "yAxisIndex": 1,
            "legendHoverLink": true,
            "data": [
                100.0,
                1.5,
                2.2
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barMaxWidth": 45,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "distance": 2,
                "margin": 8,
                "fontSize": 13,
                "fontWeight": "bold",
                "formatter": function(params) {return params.value.toLocaleString() + '\u4e07';},
                "valueAnimation": false
            },
            "itemStyle": {
                "color": "#008000"
            }
        },
        {
            "type": "bar",
            "name": "\u672c\u671f",
            "xAxisIndex": 1,
            "yAxisIndex": 1,
            "legendHoverLink": true,
            "data": [
                120.0,
                1.8,
                3.2
            ],
            "realtimeSort": false,
            "showBackground": false,
            "stackStrategy": "samesign",
            "cursor": "pointer",
            "barMaxWidth": 45,
            "barMinHeight": 0,
            "barCategoryGap": "20%",
            "barGap": "30%",
            "large": false,
            "largeThreshold": 400,
            "seriesLayoutBy": "column",
            "datasetIndex": 0,
            "clip": true,
            "zlevel": 0,
            "z": 2,
            "label": {
                "show": true,
                "position": "top",
                "distance": 2,
                "margin": 8,
                "fontSize": 13,
                "fontWeight": "bold",
                "formatter": function(params) {return params.value.toLocaleString() + '\u4e07';},
                "valueAnimation": false
            },
            "itemStyle": {
                "color": "#FFDB5C"
            }
        }
    ],
    "legend": [
        {
            "data": [
                "\u671f\u521d",
                "\u671f\u672b"
            ],
            "selected": {},
            "show": true,
            "left": "35%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        },
        {
            "data": [
                "\u4e0a\u671f",
                "\u672c\u671f"
            ],
            "selected": {},
            "show": true,
            "left": "79%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        }
    ],
    "tooltip": {
        "show": true,
        "trigger": "item",
        "triggerOn": "mousemove|click",
        "axisPointer": {
            "type": "line"
        },
        "showContent": true,
        "alwaysShowContent": false,
        "showDelay": 0,
        "hideDelay": 100,
        "enterable": false,
        "confine": false,
        "appendToBody": false,
        "transitionDuration": 0.4,
        "textStyle": {
            "fontSize": 14
        },
        "borderWidth": 0,
        "padding": 5,
        "order": "seriesAsc"
    },
    "xAxis": [
        {
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 0,
            "axisLabel": {
                "show": true,
                "margin": 8,
                "valueAnimation": false
            },
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0,
            "data": [
                "\u5e94\u4ea4\u7a0e\u8d39"
            ]
        },
        {
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 1,
            "axisLabel": {
                "show": true,
                "margin": 8,
                "valueAnimation": false
            },
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0,
            "data": [
                "\u8425\u4e1a\u6536\u5165",
                "\u7a0e\u91d1\u53ca\u9644\u52a0",
                "\u6240\u5f97\u7a0e\u8d39\u7528"
            ]
        }
    ],
    "yAxis": [
        {
            "name": "\u91d1\u989d(\u4e07\u5143)",
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 0,
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0
        },
        {
            "name": "\u91d1\u989d(\u4e07)",
            "show": true,
            "scale": false,
            "nameLocation": "end",
            "nameGap": 15,
            "gridIndex": 1,
            "inverse": false,
            "offset": 0,
            "splitNumber": 5,
            "minInterval": 0,
            "splitLine": {
                "show": true,
                "lineStyle": {
                    "show": true,
                    "width": 1,
                    "opacity": 1,
                    "curveness": 0,
                    "type": "solid"
                }
            },
            "animation": true,
            "animationThreshold": 2000,
            "animationDuration": 1000,
            "animationEasing": "cubicOut",
            "animationDelay": 0,
            "animationDurationUpdate": 300,
            "animationEasingUpdate": "cubicOut",
            "animationDelayUpdate": 0
        }
    ],
    "title": [
        {
            "show": true,
            "text": "\u5e94\u4ea4\u7a0e\u8d39\u671f\u521d\u671f\u672b\u5bf9\u6bd4",
            "target": "blank",
            "subtarget": "blank",
            "left": "17%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        },
        {
            "show": true,
            "text": "\u5176\u4ed6\u76f8\u5173\u6570\u636e",
            "target": "blank",
            "subtarget": "blank",
            "left": "68%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        }
    ],
    "toolbox": {
        "show": false,
        "orient": "horizontal",
        "itemSize": 15,
        "itemGap": 10,
        "left": "80%",
        "feature": {
            "saveAsImage": {
                "type": "png",
                "backgroundColor": "auto",
                "connectedBackgroundColor": "#fff",
                "show": true,
                "title": "\u4fdd\u5b58\u4e3a\u56fe\u7247",
                "pixelRatio": 1
            },
            "restore": {
                "show": true,
                "title": "\u8fd8\u539f"
            },
            "dataView": {
                "show": true,
                "title": "\u6570\u636e\u89c6\u56fe",
                "readOnly": false,
                "lang": [
                    "\u6570\u636e\u89c6\u56fe",
                    "\u5173\u95ed",
                    "\u5237\u65b0"
                ],
                "backgroundColor": "#fff",
                "textareaColor": "#fff",
                "textareaBorderColor": "#333",
                "textColor": "#000",
                "buttonColor": "#c23531",
                "buttonTextColor": "#fff"
            },
            "dataZoom": {
                "show": true,
                "title": {
                    "zoom": "\u533a\u57df\u7f29\u653e",
                    "back": "\u533a\u57df\u7f29\u653e\u8fd8\u539f"
                },
                "icon": {},
                "filterMode": "filter"
            },
            "magicType": {
                "show": true,
                "type": [
                    "line",
                    "bar",
                    "stack",
                    "tiled"
                ],
                "title": {
                    "line": "\u5207\u6362\u4e3a\u6298\u7ebf\u56fe",
                    "bar": "\u5207\u6362\u4e3a\u67f1\u72b6\u56fe",
                    "stack": "\u5207\u6362\u4e3a\u5806\u53e0",
                    "tiled": "\u5207\u6362\u4e3a\u5e73\u94fa"
                },
                "icon": {}
            }
        }
    },
    "grid": [
        {
            "show": false,
            "zlevel": 0,
            "z": 2,
            "left": "5%",
            "right": "55%",
            "containLabel": false,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderWidth": 1,
            "shadowOffsetX": 0,
            "shadowOffsetY": 0
        },
        {
            "show": false,
            "zlevel": 0,
            "z": 2,
            "left": "50%",
            "top": "12%",
            "right": "3%",
            "bottom": "14%",
            "containLabel": false,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderWidth": 1,
            "shadowOffsetX": 0,
            "shadowOffsetY": 0
        }
    ]
}},{metadata:{"id": "historical_chart_5", "theme": "light", "width": "1100px", "height": "500px"},option:{
    "animation": true,
    "animationThreshold": 2000,
    "animationDuration": 1000,
    "animationEasing": "cubicOut",
    "animationDelay": 0,
    "animationDurationUpdate": 300,
    "animationEasingUpdate": "cubicOut",
    "animationDelayUpdate": 0,
    "aria": {
        "enabled": false
    },
    "series": [
        {
            "type": "bar3D",
            "data": [
                [
                    0,
                    0,
                    15.0
                ],
                [
                    1,
                    0,
                    1.8
                ],
                [
                    2,
                    0,
                    8.8
                ],
                [
                    3,
                    0,
                    0.9
                ]
            ],
            "label": {
                "show": true,
                "position": "top",
                "color": "#333",
                "margin": 8,
                "fontSize": 14,
                "formatter": function(params) {var asset_category = ['\u5e94\u6536\u8d26\u6b3e', '\u9884\u4ed8\u8d26\u6b3e', '\u5e94\u4ed8\u8d26\u6b3e', '\u5176\u4ed6\u5e94\u4ed8\u6b3e'][params.data[0]]; var period = ['\u671f\u672b\u91d1\u989d'][params.data[1]];                    return asset_category + '\n' + period + '\n' + params.data[2] + '\u4e07\u5143';},
                "valueAnimation": false
            },
            "grid3DIndex": 0,
            "itemStyle": {
                "borderColor": "rgba(255, 255, 255, 1)",
                "borderWidth": 0.0,
                "opacity": 1
            },
            "rippleEffect": {
                "show": true,
                "brushType": "stroke",
                "scale": 2.5,
                "period": 4
            },
            "viewControl": {
                "alpha": 2,
                "beta": 60,
                "distance": 80
            }
        }
    ],
    "legend": [
        {
            "data": [
                ""
            ],
            "selected": {},
            "show": true,
            "padding": 5,
            "itemGap": 10,
            "itemWidth": 25,
            "itemHeight": 14,
            "backgroundColor": "transparent",
            "borderColor": "#ccc",
            "borderRadius": 0,
            "pageButtonItemGap": 5,
            "pageButtonPosition": "end",
            "pageFormatter": "{current}/{total}",
            "pageIconColor": "#2f4554",
            "pageIconInactiveColor": "#aaa",
            "pageIconSize": 15,
            "animationDurationUpdate": 800,
            "selector": false,
            "selectorPosition": "auto",
            "selectorItemGap": 7,
            "selectorButtonGap": 10
        }
    ],
    "tooltip": {
        "show": true,
        "trigger": "item",
        "triggerOn": "mousemove|click",
        "axisPointer": {
            "type": "line"
        },
        "showContent": true,
        "alwaysShowContent": false,
        "showDelay": 0,
        "hideDelay": 100,
        "enterable": false,
        "confine": false,
        "appendToBody": false,
        "transitionDuration": 0.4,
        "formatter": function(params) {var asset_category = ['\u5e94\u6536\u8d26\u6b3e', '\u9884\u4ed8\u8d26\u6b3e', '\u5e94\u4ed8\u8d26\u6b3e', '\u5176\u4ed6\u5e94\u4ed8\u6b3e'][params.data[0]]; var period = ['\u671f\u672b\u91d1\u989d'][params.data[1]];                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '\u4e07\u5143';},
        "textStyle": {
            "fontSize": 14
        },
        "borderWidth": 0,
        "padding": 5,
        "order": "seriesAsc"
    },
    "xAxis3D": {
        "data": [
            "\u5e94\u6536\u8d26\u6b3e",
            "\u9884\u4ed8\u8d26\u6b3e",
            "\u5e94\u4ed8\u8d26\u6b3e",
            "\u5176\u4ed6\u5e94\u4ed8\u6b3e"
        ],
        "show": true,
        "scale": false,
        "grid3DIndex": 0,
        "nameGap": 20,
        "logBase": 10,
        "type": "category",
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        }
    },
    "yAxis3D": {
        "data": [
            "\u671f\u672b\u91d1\u989d"
        ],
        "show": true,
        "scale": false,
        "grid3DIndex": 0,
        "nameGap": 20,
        "logBase": 10,
        "type": "category",
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        }
    },
    "zAxis3D": {
        "show": true,
        "scale": false,
        "grid3DIndex": 0,
        "nameGap": 20,
        "logBase": 10,
        "type": "value",
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        }
    },
    "grid3D": {
        "boxWidth": 220,
        "boxHeight": 90,
        "boxDepth": 80,
        "splitLine": {
            "show": true,
            "lineStyle": {
                "show": true,
                "width": 1,
                "opacity": 1,
                "curveness": 0,
                "type": "solid"
            }
        },
        "environment": "auto",
        "viewControl": {
            "autoRotate": false,
            "autoRotateSpeed": 10,
            "rotateSensitivity": 1,
            "alpha": 20,
            "beta": 40,
            "minAlpha": -90,
            "maxAlpha": 90
        },
        "zlevel": -10,
        "left": "auto",
        "top": "auto",
        "right": "auto",
        "bottom": "auto"
    },
    "title": [
        {
            "show": true,
            "text": "\u76f8\u5173\u5f80\u6765\u79d1\u76ee\u6c47\u603b",
            "target": "blank",
            "subtarget": "blank",
            "left": "43%",
            "top": "1%",
            "padding": 5,
            "itemGap": 10,
            "textAlign": "auto",
            "textVerticalAlign": "auto",
            "triggerEvent": false
        }
    ],
    "toolbox": {
        "show": false,
        "orient": "horizontal",
        "itemSize": 15,
        "itemGap": 10,
        "left": "80%",
        "feature": {
            "saveAsImage": {
                "type": "png",
                "backgroundColor": "auto",
                "connectedBackgroundColor": "#fff",
                "show": true,
                "title": "\u4fdd\u5b58\u4e3a\u56fe\u7247",
                "pixelRatio": 1
            },
            "restore": {
                "show": true,
                "title": "\u8fd8\u539f"
            },
            "dataView": {
                "show": true,
                "title": "\u6570\u636e\u89c6\u56fe",
                "readOnly": false,
                "lang": [
                    "\u6570\u636e\u89c6\u56fe",
                    "\u5173\u95ed",
                    "\u5237\u65b0"
                ],
                "backgroundColor": "#fff",
                "textareaColor": "#fff",
                "textareaBorderColor": "#333",
                "textColor": "#000",
                "buttonColor": "#c23531",
                "buttonTextColor": "#fff"
            },
            "dataZoom": {
                "show": true,
                "title": {
                    "zoom": "\u533a\u57df\u7f29\u653e",
                    "back": "\u533a\u57df\u7f29\u653e\u8fd8\u539f"
                },
                "icon": {},
                "filterMode": "filter"
            },
            "magicType": {
                "show": true,
                "type": [
                    "line",
                    "bar",
                    "stack",
                    "tiled"
                ],
                "title": {
                    "line": "\u5207\u6362\u4e3a\u6298\u7ebf\u56fe",
                    "bar": "\u5207\u6362\u4e3a\u67f1\u72b6\u56fe",
                    "stack": "\u5207\u6362\u4e3a\u5806\u53e0",
                    "tiled": "\u5207\u6362\u4e3a\u5e73\u94fa"
                },
                "icon": {}
            }
        }
    },
    "visualMap": {
        "show": true,
        "type": "continuous",
        "min": 0,
        "max": 100,
        "inRange": {
            "color": [
                "#313695",
                "#4575b4",
                "#74add1",
                "#abd9e9",
                "#e0f3f8",
                "#ffffbf",
                "#fee090",
                "#fdae61",
                "#f46d43",
                "#d73027",
                "#a50026"
            ]
        },
        "calculable": true,
        "inverse": false,
        "splitNumber": 5,
        "hoverLink": true,
        "orient": "vertical",
        "padding": 5,
        "showLabel": true,
        "itemWidth": 20,
        "itemHeight": 140,
        "borderWidth": 0
    }
}}]