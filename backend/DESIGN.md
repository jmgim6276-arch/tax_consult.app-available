---
name: 财税用户管理后台
description: 沿用 Django admin 的内部运营界面；与根目录的 Qt 设计系统分开。
colors:
  admin-blue: "#417690"
  surface: "#ffffff"
  text: "#333333"
  link: "#417893"
  border: "#cccccc"
  error: "#ba2121"
typography:
  headline:
    fontFamily: "Segoe UI, system-ui, Roboto, Helvetica Neue, Arial, sans-serif"
    fontSize: "1.25rem"
    fontWeight: 300
  body:
    fontFamily: "Segoe UI, system-ui, Roboto, Helvetica Neue, Arial, sans-serif"
    fontSize: "0.875rem"
    fontWeight: 400
rounded:
  control: "4px"
---

# Design System: 财税用户管理后台

## Overview

**Creative North Star: "原生后台操作台"**

继承已安装 Django admin 的界面：紧凑表格、带标签的表单、明确的操作入口。事实来源为 Django `base.css`、`forms.css`、`responsive.css` 和本目录 `templates/admin/accounts/`，不把桌面 Qt 的配色或控件规则用于后台。

**Key Characteristics:**
- 文本和表格承载信息。
- 字段标签、帮助文字和错误提示保持在操作上下文中。
- 继承 Django 的主题及响应式行为。

## Colors

后台蓝用于顶栏和模块栏；白色作为内容底色，深色正文、蓝色链接、灰色边框和红色错误提示分工明确。上方记录浅色主题中的复用值；运行时仍以安装版本的 Django CSS 变量为准。本次截图只验证浅色主题。

## Typography

沿用后台的系统字体栈及平台中文字体回退。页面标题为轻字重，正文保持常规字重，模块标题强调分组。这里是内部操作界面，不引入展示字体或图片文字。

## Layout

桌面页面使用顶栏、面包屑、侧栏与主内容区；表格、表单和帮助段落沿现有内容流排布。Django 在 1024px 和 767px 断点调整布局，窄屏将操作及筛选内容纵向排列。使用模板继承扩展内容，不复制完整管理页面。

## Elevation & Depth

主要依靠底色、细边框和模块标题条区分区域。本轮未增加阴影、浮层或动画。

## Shapes

表格与模块保持平直边界；输入框和表单按钮沿用控件圆角。列表添加入口沿用 Django 自带的圆角工具按钮。

## Components

表单使用可见标签、帮助文字和原生输入控件，服务端校验错误保留在相应表单中。按钮、链接与输入框的悬停、焦点、禁用和错误状态继承 Django CSS，不另造一套状态样式。

导航按操作者职责命名；具体开户流程及客户密码归属见 [使用说明](README.md)，不把页面业务流程转换成全局视觉规则。现有 OTP 内部英文是上游文案边界，不作为未来页面的首选术语。

## Do's and Don'ts

- Do 使用现有管理模板和 Django CSS 变量扩展后台。
- Do 在后台专属边界记录界面事实，与 Qt 桌面设计分开。
- Don't 将本轮浅色截图验收等同于完整主题、交互状态或计算对比度验收。

本轮 8 张桌面/窄屏截图的独立复核结论为 `ship`；检测器为降级模式。证据与限定范围见 [手机号开户记录](../docs/backend-phone-opening-20260918.md)。
