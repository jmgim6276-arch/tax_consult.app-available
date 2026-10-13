(() => {
  const U = window.AppUtil;
  const $ = id => document.getElementById(id);
  const state = {regions:[], current:null, draft:null};
  const editable = record => ({bases:record.bases, rates_percent:record.rates_percent, effective_from:record.effective_from, effective_to:record.effective_to, review_status:record.review_status});
  const isDirty = () => state.current && JSON.stringify(editable(state.current)) !== JSON.stringify(editable(state.draft));

  function notice(message, error=false) {
    const element = $("notice");
    element.textContent = message;
    element.classList.toggle("error", error);
    element.hidden = false;
  }
  function setDirtyState() {
    const dirty = isDirty();
    document.querySelectorAll("#save-button,#save-button-bottom").forEach(button => {button.disabled = !dirty;});
    $("dirty-state").textContent = dirty ? "有未保存的修改" : "所有修改已保存";
  }
  function renderList() {
    const query = $("region-search").value.trim().toLowerCase();
    const matches = state.regions.filter(region => region.name.toLowerCase().includes(query));
    $("region-count").textContent = String(matches.length);
    if (!matches.length) { $("region-list").innerHTML = '<div class="empty-copy">没有找到匹配地区</div>'; return; }
    const makeButton = region => `<button type="button" class="region-button${state.current?.id === region.id ? " active" : ""}" data-region="${region.id}" aria-current="${state.current?.id === region.id ? "page" : "false"}"><span>${U.escape(region.name)}</span><span class="small-dot"></span></button>`;
    const cities = matches.filter(region => state.regions.indexOf(region) < 9);
    const others = matches.filter(region => state.regions.indexOf(region) >= 9);
    $("region-list").innerHTML = (cities.length ? `<div class="region-group-label">常用城市</div>${cities.map(makeButton).join("")}` : "") + (others.length ? `<div class="region-group-label">省级及其他</div>${others.map(makeButton).join("")}` : "");
  }
  function renderRates() {
    $("rate-body").innerHTML = U.items.map(([key, label]) => {
      const rates = state.draft.rates_percent[key];
      const input = side => `<input type="number" data-rate="${key}.${side}" min="0" max="100" step="0.01" inputmode="decimal" aria-label="${U.escape(label)}${side === "employee" ? "个人" : "单位"}比例" value="${rates[side] ?? ""}" placeholder="—">`;
      return `<tr><td>${U.escape(label)}</td><td>${input("employee")}</td><td>${input("employer")}</td><td class="amount" data-amount="${key}.employee">—</td><td class="amount" data-amount="${key}.employer">—</td></tr>`;
    }).join("");
  }
  function renderEditor() {
    const draft = state.draft;
    $("page-title").textContent = `${draft.name} · 缴费参数`;
    $("review-status").textContent = draft.review_status;
    $("status-dot").classList.toggle("reviewed", draft.review_status === "已复核");
    $("source-time").textContent = `录屏位置 ${draft.source_video_seconds.toFixed(1)} 秒`;
    document.querySelectorAll("[data-base]").forEach(input => {const [group,side]=input.dataset.base.split(".");input.value=draft.bases[group][side];});
    $("effective-from").value = draft.effective_from || "";
    $("effective-to").value = draft.effective_to || "";
    $("review-status-input").value = draft.review_status;
    renderRates();
    renderPreview();
    renderList();
    setDirtyState();
  }
  function renderPreview() {
    if (!state.draft) return;
    const result = U.calculate(state.draft, $("salary-input").value);
    $("preview-region").textContent = state.draft.name;
    $("preview-social-base").textContent = U.plain(result.socialBase);
    $("preview-housing-base").textContent = U.plain(result.housingBase);
    $("preview-employee-total").textContent = U.money(result.employeeTotal);
    $("preview-employer-total").textContent = U.money(result.employerTotal);
    $("preview-rows").innerHTML = `<div class="preview-row preview-row-head"><span class="label">项目</span><span class="side">个人</span><span class="side">单位</span></div>` + result.rows.map(row => `<div class="preview-row"><span class="label">${row.name}</span><span class="value">${U.plain(row.employee)}</span><span class="value">${U.plain(row.employer)}</span></div>`).join("");
    result.rows.forEach(row => {
      document.querySelector(`[data-amount="${row.key}.employee"]`).textContent = U.plain(row.employee);
      document.querySelector(`[data-amount="${row.key}.employer"]`).textContent = U.plain(row.employer);
    });
  }
  function selectRegion(id) {
    if (isDirty() && !window.confirm("当前地区有未保存的修改。确定切换并放弃这些修改吗？")) return;
    const region = state.regions.find(item => item.id === id);
    if (!region) return;
    state.current = region;
    state.draft = structuredClone(region);
    $("notice").hidden = true;
    renderEditor();
  }
  function updateDraft(event) {
    if (!state.draft) return;
    const target = event.target;
    if (target.dataset.base) {
      const [group, side] = target.dataset.base.split(".");
      state.draft.bases[group][side] = Number(target.value);
    } else if (target.dataset.rate) {
      const [item, side] = target.dataset.rate.split(".");
      state.draft.rates_percent[item][side] = target.value === "" ? null : Number(target.value);
    } else if (target.id === "effective-from") state.draft.effective_from = target.value || null;
    else if (target.id === "effective-to") state.draft.effective_to = target.value || null;
    else if (target.id === "review-status-input") state.draft.review_status = target.value;
    else return;
    $("review-status").textContent = state.draft.review_status;
    $("status-dot").classList.toggle("reviewed", state.draft.review_status === "已复核");
    setDirtyState();
    renderPreview();
  }
  async function save() {
    if (!state.draft || !isDirty()) return;
    const buttons = document.querySelectorAll("#save-button,#save-button-bottom");
    buttons.forEach(button => {button.disabled = true; button.textContent = "保存中…";});
    try {
      const payload = {...editable(state.draft), version:state.current.version || 1};
      const data = await U.api(`/api/regions/${state.current.id}`, {method:"PUT",headers:{"Content-Type":"application/json"},body:JSON.stringify(payload)});
      const index = state.regions.findIndex(item => item.id === data.region.id);
      state.regions[index] = data.region;
      state.current = data.region;
      state.draft = structuredClone(data.region);
      notice(`${data.region.name}的参数已保存。前端再次请求接口时会读取新值。`);
      setDirtyState();
    } catch (error) {
      notice(error.message, true);
      buttons.forEach(button => {button.disabled = false;});
    } finally {buttons.forEach(button => {button.textContent = "保存修改";});}
  }
  document.addEventListener("input", updateDraft);
  document.addEventListener("change", updateDraft);
  $("region-list").addEventListener("click", event => {const button=event.target.closest("[data-region]");if(button)selectRegion(button.dataset.region);});
  $("region-search").addEventListener("input", renderList);
  $("salary-input").addEventListener("input", renderPreview);
  $("save-button").addEventListener("click", save);
  $("save-button-bottom").addEventListener("click", save);
  window.addEventListener("beforeunload", event => {if(isDirty()){event.preventDefault();event.returnValue="";}});
  U.api("/api/regions").then(data => {state.regions=data.regions;selectRegion(data.regions[0].id);}).catch(error => {notice(`无法加载地区参数：${error.message}`,true);$("region-list").innerHTML='<div class="empty-copy">加载失败，请刷新页面重试</div>';});
})();
