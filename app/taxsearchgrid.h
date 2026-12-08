#ifndef TAXSEARCHGRID_H
#define TAXSEARCHGRID_H

#include <algorithm>
#include <cmath>
#include <limits>
#include <utility>
#include <vector>

namespace TaxSearch {
// The wage and annual one-off bonus tables use the same annual boundaries.
static const double brackets[] = {0, 36000, 144000, 300000, 420000, 660000, 960000};

class Grid {
public:
    Grid(double first, double last, double step=50, bool tight=false)
        : m_first(first), m_last(last), m_step(step), m_tight(tight) {
        near(first);
        near(last);
    }
    void near(double crossing) {
        if (!std::isfinite(crossing) || crossing < m_first-2*m_step || crossing > m_last+2*m_step) return;
        const double raw=(crossing-m_first)/m_step;
        const long long lower = static_cast<long long>(std::floor(raw));
        const long long left=m_tight && raw-lower>1e-8 ? lower : lower-1;
        const long long right=m_tight && lower+1-raw>1e-8 ? lower+1 : lower+2;
        for (long long index=std::max(0LL, left); index<=right; ++index) {
            const double point = m_first + index*m_step;
            if (point <= m_last) m_points.push_back(point);
        }
    }
    std::vector<double> points() {
        std::sort(m_points.begin(), m_points.end());
        m_points.erase(std::unique(m_points.begin(), m_points.end()), m_points.end());
        return std::move(m_points);
    }
private:
    double m_first, m_last, m_step;
    bool m_tight;
    std::vector<double> m_points;
};

inline std::vector<double> salaries(double first, double last, double salaryOffset, double bonusBudget, int months) {
    Grid grid(first,last);
    for (double threshold : brackets) {
        grid.near((threshold-salaryOffset)/months);
        grid.near((bonusBudget-threshold)/months);
    }
    return grid.points();
}

// Within a single bonus bracket the separated tax falls until the wage
// reaches the same marginal rate, then stays flat, then rises. The first
// feasible salary at that rate (or the nearest bracket endpoint) suffices.
struct SalaryCandidates {
    double data[21];
    size_t count=0;
    const double* begin() const { return data; }
    const double* end() const { return data+count; }
};

inline SalaryCandidates separateSalaries(double first, double last, double salaryOffset, double budget, int months) {
    SalaryCandidates values;
    if (last<first) return values;
    const auto index = [first](double value) { return (value-first)/50; };
    const long long maxIndex=static_cast<long long>(std::floor(index(last)));
    for (size_t i=0;i<7;++i) {
        const long long lo=i==6 ? 0 : std::max(0LL,static_cast<long long>(std::ceil(index((budget-brackets[i+1])/months))));
        const long long hi=i==0 ? maxIndex : std::min(maxIndex,static_cast<long long>(std::ceil(index((budget-brackets[i])/months)))-1);
        if (lo>hi) continue;
        const long long optimum=static_cast<long long>(std::ceil(index((brackets[i]-salaryOffset)/months)));
        const long long point=std::max(lo,std::min(optimum,hi));
        // Both sides also handle floating point representations of exact grid ties.
        for (long long step=std::max(0LL,point-1);step<=std::min(maxIndex,point+1);++step)
            values.data[values.count++]=first+step*50;
    }
    std::sort(values.data,values.data+values.count);
    values.count=std::unique(values.data,values.data+values.count)-values.data;
    return values;
}

inline std::vector<double> bonuses(double budget, double taxableIfAllSalary) {
    Grid grid(0,budget);
    for (double threshold : brackets) {
        grid.near(threshold);
        grid.near(taxableIfAllSalary-threshold);
    }
    return grid.points();
}

inline void crossing(Grid& grid, double x0, double x1, double f0, double f1, double target) {
    if (f0 == f1 || target < std::min(f0,f1) || target > std::max(f0,f1)) return;
    grid.near(x0 + (target-f0)*(x1-x0)/(f1-f0));
}

template<class TaxableLabor, class LowerBound>
std::vector<double> laborPayments(double gross, double wageFloor, double minimumContributions,
                                  double deductions, int months, int payments, TaxableLabor taxableLabor,
                                  LowerBound potentiallyOptimal) {
    const double limit = gross-minimumContributions*months;
    const double period = months*50.0;
    const long long whole = static_cast<long long>(wageFloor);
    const double first = whole%50 ? whole+(50-whole%50) : wageFloor;
    std::vector<double> cuts = {0, 800.0*payments, 1010.0*payments, 4040.0*payments, 101000.0*payments};
    std::vector<std::pair<double,double>> ranges;
    for (size_t i=0; i<cuts.size(); ++i) {
        const double left=cuts[i], right=i+1<cuts.size()?std::min(cuts[i+1],limit):limit;
        if (left>right) continue;
        // Exact regime boundaries are separate because VAT is discontinuous.
        if (left==right) continue;
        double lo=std::floor(left/50)*50+50;
        double hi=std::ceil(right/50)*50-50;
        if (lo<=hi && potentiallyOptimal(lo,hi))
            ranges.emplace_back(lo,hi);
    }
    std::vector<double> values;
    // Holding labor modulo 50*months fixes the last attainable bonus in
    // each bracket. Between successive VAT/cost boundaries labor is affine.
    for (int r=0; r<months; ++r) {
        const double origin=r*50.0;
        Grid candidates(origin,limit,period,true);
        candidates.near(gross-first*months);
        // Exact boundaries and adjacent grid samples, independent of residues.
        for (double edge : cuts)
            if (edge>=origin && std::fmod(edge-origin,period)==0 && edge<=limit) values.push_back(edge);
        for (auto interval : ranges) {
            const double a=origin+period*std::max(0.0,std::ceil((interval.first-origin)/period));
            const double b=origin+period*std::floor((interval.second-origin)/period);
            if (a>b) continue;
            Grid within(a,b,period,true);
            const double fa=taxableLabor(a), fb=taxableLabor(b);
            for (double salary : brackets) {
                crossing(within,a,b,fa,fb,deductions+salary-first*months);
                crossing(within,a,b,fa,fb,deductions+salary-wageFloor*months);
            }
            for (double bonus : brackets) {
                const double maxBonus=gross-first*months-origin;
                const double above=maxBonus-std::floor((maxBonus-bonus)/period)*period;
                for (double feasibleBonus : {above-period,above,above+period}) {
                    within.near(gross-first*months-feasibleBonus);
                    for (double salary : brackets)
                        crossing(within,a,b,a-fa,b-fb,gross-deductions-salary-feasibleBonus);
                }
            }
            auto points=within.points();
            values.insert(values.end(),points.begin(),points.end());
        }
        auto points=candidates.points();
        values.insert(values.end(),points.begin(),points.end());
    }
    std::sort(values.begin(),values.end());
    values.erase(std::unique(values.begin(),values.end()),values.end());
    return values;
}

inline std::vector<double> companyPayroll(double budget, double profitBeforePayroll, double deductions,
                                          double otherSalary, double otherBonus, int recipients) {
    Grid grid(0,budget,600);
    grid.near(profitBeforePayroll);
    grid.near(profitBeforePayroll-3000000);
    for (double bonus : brackets) {
        grid.near(bonus*recipients);
        for (double salary : brackets) {
            grid.near(deductions-otherSalary-otherBonus+(salary+bonus)*recipients);
        }
        grid.near(deductions-otherSalary+bonus*recipients);
    }
    auto points=grid.points();
    if (points.empty() || points.back()!=budget) points.push_back(budget);
    return points;
}
}
#endif
