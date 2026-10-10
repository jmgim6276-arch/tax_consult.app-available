window.AppUtil = (() => {
  const items = [
    ["pension", "养老保险"], ["medical", "医疗保险"], ["unemployment", "失业保险"],
    ["injury", "工伤保险"], ["maternity", "生育保险"], ["housing", "基本住房公积金"],
    ["supplementary_housing", "补充住房公积金"]
  ];
  const money = value => value === null || value === undefined ? "—" : "¥" + Number(value).toLocaleString("zh-CN", {minimumFractionDigits:2, maximumFractionDigits:2});
  const plain = value => value === null || value === undefined ? "—" : Number(value).toLocaleString("zh-CN", {minimumFractionDigits:2, maximumFractionDigits:2});
  const rate = value => value === null || value === undefined ? "—" : Number(value).toFixed(2) + "%";
  const round = value => Math.round((value + Number.EPSILON) * 100) / 100;
  const clamp = (value, min, max) => Math.max(min, Math.min(value, max));
  const escape = text => String(text).replace(/[&<>"']/g, character => ({"&":"&amp;","<":"&lt;",">":"&gt;","\"":"&quot;","'":"&#39;"})[character]);
  function calculate(region, monthlySalary) {
    const salary = Math.max(0, Number(monthlySalary) || 0);
    const socialBase = clamp(salary, region.bases.social.min, region.bases.social.max);
    const housingBase = clamp(salary, region.bases.housing.min, region.bases.housing.max);
    let employeeSocial = 0, employeeHousing = 0, employerTotal = 0;
    const rows = items.map(([key, name]) => {
      const base = key.includes("housing") ? housingBase : socialBase;
      const rates = region.rates_percent[key];
      const employee = rates.employee === null ? null : round(base * rates.employee / 100);
      const employer = rates.employer === null ? null : round(base * rates.employer / 100);
      if (key.includes("housing")) employeeHousing += employee || 0;
      else employeeSocial += employee || 0;
      employerTotal += employer || 0;
      return {key, name, employeeRate:rates.employee, employerRate:rates.employer, employee, employer};
    });
    return {socialBase, housingBase, rows, employeeSocial:round(employeeSocial), employeeHousing:round(employeeHousing), employeeTotal:round(employeeSocial + employeeHousing), employerTotal:round(employerTotal)};
  }
  async function api(path, options) {
    const response = await fetch(path, options);
    const data = await response.json();
    if (!response.ok) throw new Error(data.error || "请求失败，请稍后重试");
    return data;
  }
  return {items, money, plain, rate, calculate, escape, api};
})();
