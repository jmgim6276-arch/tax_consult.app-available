#pragma once
#include "socialcontribution.h"
#include "deductionitems.h"
#include "minimumwagecatalog.h"

struct BonusPlanningState
{
    SocialContributionRules social;
    DeductionSnapshot deductions;
    MinimumWageSelection minimum;
};
