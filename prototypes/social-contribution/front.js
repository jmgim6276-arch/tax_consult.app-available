(() => {
  const U = {
    items: [
      ["pension", "养老保险"], ["medical", "医疗保险"], ["unemployment", "失业保险"],
      ["injury", "工伤保险"], ["maternity", "生育保险"], ["housing", "基本住房公积金"],
      ["supplementary_housing", "补充住房公积金"]
    ],
    async api(path, options) {
      const response = await fetch(path, options);
      const data = await response.json();
      if (!response.ok) throw new Error(data.error || "请求失败，请稍后重试");
      return data;
    }
  };
  const $ = id => document.getElementById(id);
  const DEFAULT_KEY = "social-contribution-default-v1";
  const state = {regions: [], region: null, rates: null, result: null, request: 0, timer: null};

  const display = value => value === null || value === undefined ? "" : String(Number(value));
  const copy = value => JSON.parse(JSON.stringify(value));

  function status(message) { $("front-status").textContent = message || ""; }

  function currentSelection() {
    if (!state.region || !state.rates) return null;
    return {
      region_id: state.region.id,
      region_version: state.region.version,
      rates_percent: copy(state.rates)
    };
  }

  function renderRegions() {
    const grid = $("region-grid");
    grid.replaceChildren();
    state.regions.forEach(region => {
      const button = document.createElement("button");
      button.type = "button";
      button.textContent = region.name;
      button.dataset.regionId = region.id;
      button.setAttribute("aria-pressed", String(region.id === state.region?.id));
      if (region.id === state.region?.id) button.classList.add("active");
      grid.appendChild(button);
    });
  }

  function renderBases() {
    const bases = state.region.bases;
    $("social-min").textContent = display(bases.social.min);
    $("social-max").textContent = display(bases.social.max);
    $("housing-min").textContent = display(bases.housing.min);
    $("housing-max").textContent = display(bases.housing.max);
  }

  function sideCell(item, side) {
    const td = document.createElement("td");
    const rate = state.rates[item[0]][side];
    if (rate === null) return td;

    const controls = document.createElement("div");
    controls.className = "contribution-controls";
    const amount = document.createElement("output");
    amount.className = "readonly-value";
    amount.dataset.amount = `${item[0]}.${side}`;
    amount.textContent = "—";
    controls.appendChild(amount);

    const rateWrap = document.createElement("span");
    rateWrap.className = "rate-wrap";
    const input = document.createElement("input");
    input.type = "number";
    input.min = "0";
    input.max = "100";
    input.step = "0.01";
    input.inputMode = "decimal";
    input.value = Number(rate).toFixed(2);
    input.dataset.rate = `${item[0]}.${side}`;
    input.setAttribute("aria-label", `${item[1]}${side === "employee" ? "个人" : "单位"}缴纳比例`);
    rateWrap.appendChild(input);
    const stepper = document.createElement("span");
    stepper.className = "stepper";
    for (const [direction, word] of [[1, "提高"], [-1, "降低"]]) {
      const button = document.createElement("button");
      button.type = "button";
      button.dataset.step = String(direction);
      button.setAttribute("aria-label", `${word}${item[1]}${side === "employee" ? "个人" : "单位"}缴纳比例`);
      stepper.appendChild(button);
    }
    rateWrap.appendChild(stepper);
    controls.appendChild(rateWrap);
    const percent = document.createElement("span");
    percent.className = "percent";
    percent.textContent = "%";
    controls.appendChild(percent);
    td.appendChild(controls);
    return td;
  }

  function renderRows() {
    const body = $("contribution-body");
    body.replaceChildren();
    U.items.forEach(item => {
      const tr = document.createElement("tr");
      const name = document.createElement("td");
      name.textContent = item[1];
      tr.appendChild(name);
      tr.appendChild(sideCell(item, "employee"));
      tr.appendChild(sideCell(item, "employer"));
      body.appendChild(tr);
    });
  }

  function renderAmounts(result) {
    result.rows.forEach(row => {
      for (const side of ["employee", "employer"]) {
        const output = document.querySelector(`[data-amount="${row.key}.${side}"]`);
        if (output) output.textContent = display(row[side]);
      }
    });
    $("employee-social").textContent = display(result.employeeSocial);
    $("employee-housing").textContent = display(result.employeeHousing);
    $("employer-total").textContent = display(result.employerTotal);
  }

  function clearAmounts() {
    document.querySelectorAll("[data-amount]").forEach(output => { output.textContent = "—"; });
    for (const id of ["employee-social", "employee-housing", "employer-total"]) $(id).textContent = "—";
  }

  function validRates() {
    for (const input of document.querySelectorAll("[data-rate]")) {
      const value = input.value.trim();
      if (value === "" || !input.checkValidity() || !Number.isFinite(Number(value))) {
        status("请将白色比例框填写为 0–100 之间的数字。");
        return false;
      }
      const [item, side] = input.dataset.rate.split(".");
      state.rates[item][side] = Number(value);
    }
    return true;
  }

  async function updatePreview() {
    const request = ++state.request;
    state.result = null;
    $("confirm-button").disabled = true;
    clearAmounts();
    if (!state.region || !validRates()) return;
    try {
      const result = await U.api("/api/public/calculate", {
        method: "POST",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify(currentSelection())
      });
      if (request !== state.request) return;
      state.result = result;
      renderAmounts(result);
      $("confirm-button").disabled = false;
      status("");
    } catch (error) {
      if (request === state.request) status(`测算失败：${error.message}`);
    }
  }

  function schedulePreview() {
    clearTimeout(state.timer);
    state.result = null;
    $("confirm-button").disabled = true;
    clearAmounts();
    state.timer = setTimeout(updatePreview, 120);
  }

  async function selectRegion(id, savedRates, savedVersion) {
    const request = ++state.request;
    clearTimeout(state.timer);
    $("confirm-button").disabled = true;
    status("");
    try {
      const region = await U.api(`/api/public/regions/${encodeURIComponent(id)}`);
      if (request !== state.request) return;
      state.region = region;
      state.rates = copy(region.rates_percent);
      const importIsCurrent = savedRates && savedVersion === region.version;
      if (importIsCurrent) {
        for (const [item] of U.items) {
          for (const side of ["employee", "employer"]) {
            if (state.rates[item][side] !== null && Number.isFinite(savedRates[item]?.[side])) {
              state.rates[item][side] = savedRates[item][side];
            }
          }
        }
      }
      renderRegions();
      renderBases();
      renderRows();
      await updatePreview();
      return Boolean(importIsCurrent);
    } catch (error) {
      if (request === state.request) status(`地区加载失败：${error.message}`);
      return null;
    }
  }

  function cancel() {
    if (!state.region) return;
    state.rates = copy(state.region.rates_percent);
    renderRows();
    updatePreview();
    window.dispatchEvent(new CustomEvent("social-contribution-cancel"));
  }

  $("region-grid").addEventListener("click", event => {
    const button = event.target.closest("[data-region-id]");
    if (button) selectRegion(button.dataset.regionId);
  });
  $("contribution-body").addEventListener("input", event => {
    if (event.target.matches("[data-rate]")) schedulePreview();
  });
  $("contribution-body").addEventListener("click", event => {
    const button = event.target.closest("[data-step]");
    if (!button) return;
    const input = button.closest(".rate-wrap").querySelector("[data-rate]");
    input.value = Math.max(0, Math.min(100, Math.round((Number(input.value || 0) + Number(button.dataset.step) * 0.01) * 100) / 100)).toFixed(2);
    schedulePreview();
  });
  $("confirm-button").addEventListener("click", () => {
    if (!state.result || !validRates()) return;
    window.dispatchEvent(new CustomEvent("social-contribution-confirm", {detail: currentSelection()}));
    status("已确认当前地区与比例；实际工资由程序传入计算接口。");
  });
  $("cancel-button").addEventListener("click", cancel);
  $("close-button").addEventListener("click", cancel);
  $("lookup-button").addEventListener("click", () => {
    if (!state.region) return;
    window.dispatchEvent(new CustomEvent("social-contribution-lookup", {detail: {region_id: state.region.id}}));
    status("地区基数及适用期请在后台核实。");
  });
  $("save-default").addEventListener("click", () => {
    if (!state.result || !validRates()) return;
    try {
      localStorage.setItem(DEFAULT_KEY, JSON.stringify(currentSelection()));
      status("已存为本机默认配置。");
    } catch { status("本机无法保存默认配置。"); }
  });
  $("load-default").addEventListener("click", async () => {
    try {
      const saved = JSON.parse(localStorage.getItem(DEFAULT_KEY) || "null");
      if (!saved?.region_id || !state.regions.some(region => region.id === saved.region_id)) {
        status("本机没有可导入的默认配置。");
        return;
      }
      const imported = await selectRegion(saved.region_id, saved.rates_percent, saved.region_version);
      if (imported === null) return;
      if (!imported) {
        status("后台地区参数已更新，旧默认比例未导入；请重新核对后确认。");
      } else {
        status("已导入本机默认配置。");
      }
    } catch { status("默认配置无法读取，请重新保存。"); }
  });

  window.SocialContributionPanel = {
    getSelection: currentSelection,
    calculate(monthlySalary, selection = currentSelection()) {
      if (!Number.isFinite(Number(monthlySalary)) || Number(monthlySalary) < 0) {
        return Promise.reject(new Error("月工资须为非负数字"));
      }
      if (!selection) return Promise.reject(new Error("尚未选择地区"));
      return U.api("/api/public/calculate", {
        method: "POST",
        headers: {"Content-Type": "application/json"},
        body: JSON.stringify({...selection, monthly_salary: Number(monthlySalary)})
      });
    }
  };

  U.api("/api/public/regions")
    .then(data => {
      state.regions = data.regions;
      renderRegions();
      if (state.regions.length) return selectRegion(state.regions[0].id);
      status("暂无可用地区参数。");
    })
    .catch(error => status(`地区列表加载失败：${error.message}`));
})();
