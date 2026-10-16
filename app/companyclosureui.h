#ifndef COMPANYCLOSUREUI_H
#define COMPANYCLOSUREUI_H

#include "smarttaxengine.h"
#include <QVariantMap>
#include <cmath>

namespace CompanyClosureUi {

inline QVariantMap DraftInYuan(const QVariantMap& draft,const QList<SmartTaxField>& fields)
{
    QVariantMap result=draft;
    if(draft.value("_unit").toInt()!=int(SmartTaxRequest::TenThousandYuan))return result;
    for(const SmartTaxField& field:fields)if(field.kind==SmartTaxField::Money) {
        bool ok=false;
        const double amount=draft.value(field.id).toString().trimmed().toDouble(&ok);
        if(ok && std::isfinite(amount)) {
            const double normalized=amount*10000.0;
            if(std::isfinite(normalized))result.insert(field.id,QString::number(normalized,'g',15));
        }
    }
    result.insert("_unit",int(SmartTaxRequest::Yuan));
    return result;
}

}

#endif
