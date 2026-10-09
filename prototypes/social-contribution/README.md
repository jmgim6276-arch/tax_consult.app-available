# 社保与公积金配置窗口原型

关联 [Issue #50](https://github.com/jmgim6276-arch/caishui-suiyue/issues/50)。界面逐字对照用户提供的 831×719 原图；`front.html` 是将来嵌入 Qt 的窗口原型，目前尚未接入 Qt 程序。

## 本地查看

在本目录执行 `python server.py --port 8766`，打开 `http://127.0.0.1:8766/front.html`。`http://127.0.0.1:8766/panel.html` 是技术人员维护地区基数、比例和适用期的独立页面。旧 ChatGPT 项目镜像保持只读，原来的 8765 页面未被覆盖。

前台黄色字段是只读的接口计算结果：四个上下限、七项个人/单位金额和三个合计。白色比例框与地区按钮可调整；“确定”产生 `social-contribution-confirm` 事件，`event.detail` 为地区 ID、配置版本、比例快照。“取消”恢复该地区后台比例。存为/导入默认配置只使用本机浏览器存储，不改后台地区参数。前台没有工资输入框。

## 后台计算接口

`POST /api/public/calculate` 接受下面的 JSON；省略 `monthly_salary` 时按地区最低基数生成窗口参考金额。程序内输入实际月工资后传入该字段，后台分别按社保、公积金上下限夹取基数，再逐项按比例计算、保留分位、相加为合计。`region_version` 用于拒绝已经被后台更新的配置。

```json
{
  "region_id": "region-001",
  "region_version": 1,
  "monthly_salary": 10000,
  "rates_percent": {
    "pension": {"employee": 8, "employer": 16},
    "medical": {"employee": 2, "employer": 10},
    "unemployment": {"employee": 0.5, "employer": 0.5},
    "injury": {"employee": null, "employer": 0.16},
    "maternity": {"employee": null, "employer": 1},
    "housing": {"employee": 7, "employer": 7},
    "supplementary_housing": {"employee": 0, "employer": 0}
  }
}
```

嵌入程序时，先接收“确定”的快照，再在程序自己的工资输入变化或正式测算时调用同一计算接口；不要把窗口内最低基数参考额当成实际工资结果。也可从宿主调用 `window.SocialContributionPanel.calculate(monthlySalary, selection)`。页面脚本没有缴费公式。

`regions.json`/`regions.csv` 来自用户提供的录屏整理，保留原地区称呼和画面数值；录屏未给出政策适用期，数据尚未经现行政策核验。后台演示服务只监听本机且没有管理身份认证，不是客户发布服务。

计算使用逐项分位四舍五入。福建省、河南省、湖北省、广西省的单位医疗金额及单位合计与录屏转录值各差 0.01 元；上海截图中的全部金额一致。此差异留待原程序取整方式取证，未把录屏金额写死到计算结果。

## 本阶段验证

- `python -m unittest discover -s prototypes/social-contribution -p 'test_*.py' -v`：4 项通过，覆盖上海原图金额、38 地区录屏参考、工资边界、比例调整和配置版本冲突。
- `node --check prototypes/social-contribution/front.js` 与 `python -m compileall -q prototypes/social-contribution` 通过。
- 在 Edge 无头模式检查了 [831×719](evidence/front-831x719.png) 和 [1000×800](evidence/front-1000x800.png) 两张最终页面。字段、数值、表格起止位置和按钮均按原图核对；默认配置图标仍是浏览器绘制，与原程序的蓝色实体图标有小幅差异。
- 页面初始加载及接口已在浏览器实际运行。点击、输入、确认/取消的浏览器自动操作未执行；这部分在嵌入 Qt 前仍需实测。
