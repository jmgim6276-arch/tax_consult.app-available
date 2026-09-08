    srcbfx_categories = ["营业收入", "营业成本"]
    srcbfx_data_sq = [100.00, 65.00, ]
    srcbfx_data_bq = [120.00, 72.00, ]
    srcbfx_COLOR_sq = "#EE6666"
    srcbfx_COLOR_bq = "#D14A61"
    srcbfx_bar = (
	   Bar()
        .add_xaxis(srcbfx_categories)
        .add_yaxis("", srcbfx_data_sq, 
            itemstyle_opts=opts.ItemStyleOpts(color=srcbfx_COLOR_sq), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight="bold",
            formatter=JsCode("""function(params) {return '上期\\n' + params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .add_yaxis("", srcbfx_data_bq, 
            itemstyle_opts=opts.ItemStyleOpts(color=srcbfx_COLOR_bq), label_opts=opts.LabelOpts(position='top', distance=2, font_size=14, font_weight="bold",
            formatter=JsCode("""function(params) {return '本期\\n' + params.value.toLocaleString() + '万';}""")), bar_max_width=45)
        .set_global_opts(title_opts=opts.TitleOpts(title="收入成本相关数据", pos_left="18%", pos_top="1%"),
            yaxis_opts=opts.AxisOpts(name="金额(万元)"), toolbox_opts=opts.ToolboxOpts(is_show=False),
			legend_opts=opts.LegendOpts(pos_left="35%", pos_top="3%"),
            xaxis_opts=opts.AxisOpts(axislabel_opts=opts.LabelOpts())))
    srcbfx_fy_categories = ["销售费用", "管理费用", "财务费用", "研发费用", ]
    srcbfx_fy_data = [9.00, 11.00, 1.20, 6.00, ]
    srcbfx_fy_data_sq = [8.00, 10.00, 1.40, 4.50, ]
    srcbfx_line = (
        Line()
        .add_xaxis(srcbfx_fy_categories)
        .add_yaxis("本期", srcbfx_fy_data, color="#EE6666", label_opts=opts.LabelOpts(position='top', distance=3, font_size=13, font_weight="bold", formatter=JsCode("function(params) {return '本期\\n' + params.value + '万';}")),
			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)
        .add_yaxis("上期", srcbfx_fy_data_sq, color="#D14A61", label_opts=opts.LabelOpts(position='bottom', distance=3, font_size=13, font_weight="bold", formatter=JsCode("function(params) {return '上期\\n' + params.value + '万';}")),
			linestyle_opts=opts.LineStyleOpts(width=3.5), is_smooth=True)
        .set_global_opts(title_opts=opts.TitleOpts(title="相关费用支出汇总", pos_left="67%", pos_top="1%",), tooltip_opts=opts.TooltipOpts(trigger="axis"),
            yaxis_opts=opts.AxisOpts(type_="value", name="金额（万元）", axislabel_opts=opts.LabelOpts(formatter="{value}"),),
            xaxis_opts=opts.AxisOpts(name="项目"), legend_opts=opts.LegendOpts(pos_top="7%", pos_left="67%"), toolbox_opts=opts.ToolboxOpts(is_show=False))
    )
    grid_srcbfx = (
        Grid(init_opts=opts.InitOpts(theme="light", width="1100px", height="500px"))
        .add(srcbfx_bar, grid_opts=opts.GridOpts(pos_left="5%", pos_right="55%", pos_bottom="8%"))
        .add(srcbfx_line, grid_opts=opts.GridOpts(pos_left="54%", pos_right="5%", pos_top="12%", pos_bottom="8%"))
    )
    grid_srcbfx_html = grid_srcbfx.render_embed()

    sflzbfx_categories = ["毛利率", "增值税税负率", "所得税税负率", "费用率"]
    sflzbfx_values = [40.00, 0.00, 2.67, 17.67]
    sflzbfx_min_ranges = [15.00, 2.00, 1.00, 15.00]
    sflzbfx_max_ranges = [40.00, 3.00, 2.00, 35.00]
    bar_sflzbfx = Bar().add_xaxis(sflzbfx_categories)
    bar_sflzbfx = bar_sflzbfx.add_yaxis("毛利率", [40.00, None, None, None], bar_width=25, itemstyle_opts=opts.ItemStyleOpts(color="rgba(75, 177, 106, 0.7)"), label_opts=opts.LabelOpts(position="top", formatter="{c}%"), stack="stack")
    bar_sflzbfx = bar_sflzbfx.add_yaxis("增值税税负率", [None, 0.00, None, None], bar_width=25, itemstyle_opts=opts.ItemStyleOpts(color="rgba(243, 57, 71, 0.7)"), label_opts=opts.LabelOpts(position="top", formatter="{c}%"), stack="stack")
    bar_sflzbfx = bar_sflzbfx.add_yaxis("所得税税负率", [None, None, 2.67, None], bar_width=25, itemstyle_opts=opts.ItemStyleOpts(color="rgba(243, 57, 71, 0.7)"), label_opts=opts.LabelOpts(position="top", formatter="{c}%"), stack="stack")
    bar_sflzbfx = bar_sflzbfx.add_yaxis("费用率", [None, None, None, 17.67], bar_width=25, itemstyle_opts=opts.ItemStyleOpts(color="rgba(75, 177, 106, 0.7)"), label_opts=opts.LabelOpts(position="top", formatter="{c}%"), stack="stack")
    bar_sflzbfx = bar_sflzbfx.set_series_opts(markarea_opts=opts.MarkAreaOpts(data=[[{"name": "15.0%  ~  40.0%", "xAxis": 0, "yAxis": 15.00}, {"xAxis": 0, "yAxis": 40.00}], [{"name": "2.0%  ~  3.0%", "xAxis": 1, "yAxis": 2.00}, {"xAxis": 1, "yAxis": 3.00}], [{"name": "1.0%  ~  2.0%", "xAxis": 2, "yAxis": 1.00}, {"xAxis": 2, "yAxis": 2.00}], [{"name": "15.0%  ~  35.0%", "xAxis": 3, "yAxis": 15.00}, {"xAxis": 3, "yAxis": 35.00}]], itemstyle_opts=opts.ItemStyleOpts(color="#F5AF1C", opacity=0.1)))
    bar_sflzbfx = bar_sflzbfx.set_global_opts(
        title_opts=opts.TitleOpts(title="财务指标分析(黄色为合理区间范围)", pos_left="11%", pos_top="1%",),
        xaxis_opts=opts.AxisOpts(type_="category", name="指标", axislabel_opts=opts.LabelOpts(font_weight="bold")),
        yaxis_opts=opts.AxisOpts(type_="value", name="数值(%)", min_=0, max_=50),
        legend_opts=opts.LegendOpts(is_show=False),
        graphic_opts=[opts.GraphicText(graphic_item=opts.GraphicItem(left="10%", top="90%", z=100),
                graphic_textstyle_opts=opts.GraphicTextStyleOpts(
                    font="12px Microsoft YaHei", graphic_basicstyle_opts=opts.GraphicBasicStyleOpts(fill="#666")))]
    )
    data_sflzbfx = [("营业收入", 120.00), ("营业成本", 72.00), ("城市维护建设税", 0.00), ("所得税费用", 3.20), ("期间费用", 21.20)]
    labels_sflzbfx = ["营业收入", "营业成本", "期间费用", "城市维护建设税", "所得税费用"]
    values_sflzbfx = [120.00, 72.00, 21.20, 0.00, 3.20]
    sflzbfx_custom_formatter = "{b}\n{c}万元"
    pie_sflzbfx = (
        Pie()
        .add("", data_sflzbfx, radius=["28%", "50%"], center=["75%", "62%"], color=["#EA50F0", "#CA8622", "#40B27D", "#008000", "#6D8346"])
        .set_global_opts(title_opts=opts.TitleOpts(title="关键财务数据", pos_left="69%", pos_top="1%",),
            legend_opts=opts.LegendOpts(orient="vertical", pos_top="12%", pos_left="52%"),
            tooltip_opts=opts.TooltipOpts(trigger="item", formatter="{a} <br/>{b}: {c} ({d}%)"),)
        .set_series_opts(itemstyle_opts=opts.ItemStyleOpts(color=JsCode("""function(params) {var colorList = ['#EA50F0', '#CA8622', '#40B27D', '#008000', '#6D8346'];return colorList[params.dataIndex];}""")),
            label_opts=opts.LabelOpts(formatter=sflzbfx_custom_formatter, font_size=14),avoid_label_overlap=False)
    )
    grid_sflzbfx = (
        Grid(init_opts=opts.InitOpts(theme="light", width="1100px", height="500px"))
        .add(bar_sflzbfx, grid_opts=opts.GridOpts(pos_left="5%", pos_right="55%"))
        .add(pie_sflzbfx, grid_opts=opts.GridOpts(pos_left="50%", pos_right="0%", pos_top="15%", pos_bottom="0%"))
    )
    grid_sflzbfx_html = grid_sflzbfx.render_embed()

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
    bar3d_zc = (
        Bar3D(init_opts=opts.InitOpts(theme="light", width="1100px", height="500px"))
        .add(series_name="", data=zcfx_3ddata,
            xaxis3d_opts=opts.Axis3DOpts(type_="category", data=zcfx_categories),
            yaxis3d_opts=opts.Axis3DOpts(type_="category", data=bar3d_zc_periods),
            zaxis3d_opts=opts.Axis3DOpts(type_="value"),
            grid3d_opts=opts.Grid3DOpts(width=150, height=70, depth=150),
            itemstyle_opts=opts.ItemStyleOpts(opacity=1, border_width=0.0, border_color="rgba(255, 255, 255, 1)"),
            label_opts=opts.LabelOpts(is_show=True, position="top",
                formatter=JsCode("""function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];
                    return asset_category + '\\n' + period + '\\n' + params.data[2] + '万';}""" % (str(zcfx_categories), str(bar3d_zc_periods))),
				   color="#333", font_size=14,),)
        .set_global_opts(title_opts=opts.TitleOpts(title="资产期初期末对比情况", pos_top="1%", pos_left="42%"),
            visualmap_opts=opts.VisualMapOpts(max_=100,
                range_color=["#313695", "#4575b4", "#74add1", "#abd9e9", "#e0f3f8", "#ffffbf", "#fee090", "#fdae61", "#f46d43", "#d73027", "#a50026",],),
            toolbox_opts=opts.ToolboxOpts(is_show=False),
            tooltip_opts=opts.TooltipOpts(formatter=JsCode("""function(params) {var asset_category = %s[params.data[0]]; var period = %s[params.data[1]];
                    return asset_category + '<br/>' + period + '<br/>' + params.data[2] + '万';}""" % (str(zcfx_categories), str(bar3d_zc_periods)))),)
    )
    zcfx_html = bar3d_zc.render_embed()

    yjsf_categories = ["应交税费"]
    yjsf_qcdata = [1.80]
    yjsf_qmdata = [2.10]
    yjsfqc_COLOR = "#749F83"
    yjsfqm_COLOR = "#EE6666"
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
    yjsf_cs_bqdata = [120.00, 1.80, 3.20]
    yjsf_cs_sqdata = [100.00, 1.50, 2.20]
    yjsf_cs_sq_COLOR = "#008000"
    yjsf_cs_bq_COLOR = "#FFDB5C"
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

    wlfx_categories = ["应收账款", "预付账款", "应付账款", "其他应付款", ]
    wlfx_data = [15.00, 1.80, 8.80, 0.90, ]
    color_mapping_wlfx = JsCode("function(params) { return ['#0bc325', '#2EA3BF', '#4b2ff2', '#0c4c8a'][params.dataIndex];}")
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

