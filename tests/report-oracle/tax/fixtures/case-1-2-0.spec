    wlfx_categories = ["应收账款", "预付账款", "应付账款", "其他应付款", ]
    wlfx_data = [15.00, 1.80, 8.80, 0.90, ]
    color_mapping_wlfx = JsCode("function(params) { return ['#EF4444', '#0bc325', '#F59E0B', '#316BF3'][params.dataIndex];}")
    wlfx_3d_data = [[0, 0, 15.00], [1, 0, 1.80], [2, 0, 8.80], [3, 0, 0.90], ]
    bar3d_wlfx_periods = ["期末金额", ]
    bar3d_wlfx = (
        Bar3D(init_opts=opts.InitOpts(theme="light", width="1100px", height="500px"))
        .add(series_name="", data=wlfx_3d_data,
            xaxis3d_opts=opts.Axis3DOpts(type_="category", data=wlfx_categories),
            yaxis3d_opts=opts.Axis3DOpts(type_="category", data=bar3d_wlfx_periods),
            zaxis3d_opts=opts.Axis3DOpts(type_="value"),
            grid3d_opts=opts.Grid3DOpts(width=220, height=90, depth=80),
            itemstyle_opts=opts.ItemStyleOpts(opacity=1, border_width=0.0, border_color="rgba(255, 255, 255, 1)"),
            label_opts=opts.LabelOpts(is_show=True, position="top",
                formatter=JsCode("""function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];
                    return asset_category + '\\n' + period + '\\n' + params.data[2] + '万元';}""" % (str(wlfx_categories), str(bar3d_wlfx_periods))),
				   color="#333", font_size=14,),)
        .set_series_opts(viewControl={"alpha":2, "beta":60, "distance":80})
        .set_global_opts(title_opts=opts.TitleOpts(title="相关往来科目汇总", pos_left="43%", pos_top="1%",),
            visualmap_opts=opts.VisualMapOpts(max_=100,
                range_color=["#313695", "#4575b4", "#74add1", "#abd9e9", "#e0f3f8", "#ffffbf", "#fee090", "#fdae61", "#f46d43", "#d73027", "#a50026",],),
            toolbox_opts=opts.ToolboxOpts(is_show=False),
            tooltip_opts=opts.TooltipOpts(formatter=JsCode("""function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];
                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '万元';}""" % (str(wlfx_categories), str(bar3d_wlfx_periods)))),)
    )
    wlfx_html = bar3d_wlfx.render_embed()

    zcfx_3ddata = [
        [0, 0, 7.20],
        [0, 1, 8.00],
        [1, 0, 26.00],
        [1, 1, 28.00],
        [2, 0, 2.50],
        [2, 1, 3.00],
    ]
    zcfx_categories = ["存货", "固定资产", "无形资产", ]
    zcfx_qcdata = [8.00, 28.00, 3.00, ]
    zcfx_qmdata = [7.20, 26.00, 2.50, ]
    bar3d_zc_periods = ["期末金额", "期初金额"]
    zcfxqc_COLOR = "#5793F3"
    zcfxqm_COLOR = "#6E46CB"
    zcfx_bar = (
	   Bar(init_opts=opts.InitOpts(theme="light", width="1100px", height="500px"))
        .add_xaxis(zcfx_categories)
        .add_yaxis("期初", zcfx_qcdata, 
            itemstyle_opts=opts.ItemStyleOpts(color=zcfxqc_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight="bold",
            formatter=JsCode("""function(params) {return params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .add_yaxis("期末", zcfx_qmdata, 
            itemstyle_opts=opts.ItemStyleOpts(color=zcfxqm_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight="bold",
            formatter=JsCode("""function(params) {return params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .set_global_opts(title_opts=opts.TitleOpts(title="相关资产科目汇总", pos_left="43%", pos_top="1%"),
            yaxis_opts=opts.AxisOpts(name="金额(万元)"), toolbox_opts=opts.ToolboxOpts(is_show=False),
			legend_opts=opts.LegendOpts(pos_left="63%", pos_top="1%"),
            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))
    zcfx_html = zcfx_bar.render_embed()

    bar_sflzbfx = (
        Bar()
        .add_xaxis(["毛利率", "所得税税负率", "费用率"])
        .add_yaxis("", [90.00, 10.00, 0.25], 
            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f"function(params) {{ return {['rgba(255, 219, 92, 0.8)', 'rgba(212, 130, 101, 0.8)', 'rgba(109, 131, 70, 0.8)']}[params.dataIndex]; }}"), 
            border_width=0),
            label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight="bold", formatter=JsCode("""function(params) {return params.value.toLocaleString() + '%';}""")),)
        .add_yaxis("", [27.50, 1.50, 25.00], 
            itemstyle_opts=opts.ItemStyleOpts(color=JsCode(f"function(params) {{ return {['rgba(255, 219, 92, 0.4)', 'rgba(212, 130, 101, 0.4)', 'rgba(109, 131, 70, 0.4)']}[params.dataIndex]; }}"), 
            border_width=0),
            label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight="bold", formatter=JsCode("""function(params) {return '平均值\\n' + params.value.toLocaleString() + '%';}""")),)
        .set_global_opts(title_opts=opts.TitleOpts(title="财务指标对比", pos_left="20%", pos_top="1%",), legend_opts=opts.LegendOpts(is_show=False), yaxis_opts=opts.AxisOpts(name="百分比（%）"))
    )
    data_sflzbfx = [("营业收入", 120.00), ("营业成本", 12.00), ("所得税费用", 12.00), ("期间费用", 0.30)]
    labels_sflzbfx = ["营业收入", "营业成本", "期间费用", "所得税费用"]
    values_sflzbfx = [120.00, 12.00, 0.30, 12.00]
    sflzbfx_custom_formatter = "{b}\n{c}万元"
    pie_sflzbfx = (
        Pie()
        .add("", data_sflzbfx, radius=["28%", "50%"], center=["75%", "62%"], color=["#008000", "#40B27D", "#316BF3", "#D48265"])
        .set_global_opts(title_opts=opts.TitleOpts(title="关键财务数据", pos_left="69%", pos_top="1%",),
            legend_opts=opts.LegendOpts(orient="vertical", pos_top="12%", pos_left="52%"),
            tooltip_opts=opts.TooltipOpts(trigger="item", formatter="{a} <br/>{b}: {c} ({d}%)"),)
        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode("""function(params) {var colorList = ['#008000', '#40B27D', '#316BF3', '#D48265'];return colorList[params.dataIndex];}""")),
            label_opts=opts.LabelOpts(formatter=sflzbfx_custom_formatter, font_size=14),avoid_label_overlap=False)
    )
    grid_sflzbfx = (
        Grid(init_opts=opts.InitOpts(theme="light", width="1100px", height="500px"))
        .add(bar_sflzbfx, grid_opts=opts.GridOpts(pos_left="5%", pos_right="55%"))
        .add(pie_sflzbfx, grid_opts=opts.GridOpts(pos_left="50%", pos_right="0%", pos_top="15%", pos_bottom="0%"))
    )
    grid_sflzbfx_html = grid_sflzbfx.render_embed()

    yjsf_categories = ["应交税费"]
    yjsf_qcdata = [1.20]
    yjsf_qmdata = [1.20]
    yjsfqc_COLOR = "#40B27D"
    yjsfqm_COLOR = "#FC8452"
    yjsf_bar = (
	   Bar()
        .add_xaxis(yjsf_categories)
        .add_yaxis("期初", yjsf_qcdata, 
            itemstyle_opts=opts.ItemStyleOpts(color=yjsfqc_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight="bold",
            formatter=JsCode("""function(params) {return params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .add_yaxis("期末", yjsf_qmdata, 
            itemstyle_opts=opts.ItemStyleOpts(color=yjsfqm_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight="bold",
            formatter=JsCode("""function(params) {return params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .set_global_opts(title_opts=opts.TitleOpts(title="应交税费期初期末对比", pos_left="17%", pos_top="1%"),
            yaxis_opts=opts.AxisOpts(name="金额(万元)"), toolbox_opts=opts.ToolboxOpts(is_show=False),
			legend_opts=opts.LegendOpts(pos_left="35%", pos_top="1%"),
            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))
    yjsf_cs_categories = ["营业收入", "税金及附加", "所得税费用"]
    yjsf_cs_bqdata = [120.00, 1.80, 12.00]
    yjsf_cs_sqdata = [100.00, 1.50, 2.20]
    yjsf_cs_sq_COLOR = "#D14A61"
    yjsf_cs_bq_COLOR = "#472E65"
    yjsf_cs_bar = (
	   Bar()
        .add_xaxis(yjsf_cs_categories)
        .add_yaxis("上期", yjsf_cs_sqdata, 
            itemstyle_opts=opts.ItemStyleOpts(color=yjsf_cs_sq_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight="bold",
            formatter=JsCode("""function(params) {return params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .add_yaxis("本期", yjsf_cs_bqdata, 
            itemstyle_opts=opts.ItemStyleOpts(color=yjsf_cs_bq_COLOR), label_opts=opts.LabelOpts(position='top', distance=2, font_size=13, font_weight="bold",
            formatter=JsCode("""function(params) {return params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .set_global_opts(title_opts=opts.TitleOpts(title="其他相关数据", pos_left="68%", pos_top="1%"),
            yaxis_opts=opts.AxisOpts(name="金额(万)"), toolbox_opts=opts.ToolboxOpts(is_show=False),
			legend_opts=opts.LegendOpts(pos_left="79%", pos_top="1%"),
            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))
    grid_yjsf = (
        Grid(init_opts=opts.InitOpts(theme="light", width="1100px", height="500px"))
        .add(yjsf_bar, grid_opts=opts.GridOpts(pos_left="5%", pos_right="55%"))
        .add(yjsf_cs_bar, grid_opts=opts.GridOpts(pos_left="50%", pos_right="3%", pos_top="12%", pos_bottom="14%"))
    )
    yjsf_html = grid_yjsf.render_embed()

