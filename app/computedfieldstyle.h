#pragma once

#include <QLineEdit>
#include <QVariant>

// Shared visual language for values produced by a confirmed configuration.
namespace ComputedFieldStyle {
enum State { Missing, Ready, Calculated };

inline void Apply(QLineEdit* field, State state, bool readOnly=true)
{
    if(!field)return;
    field->setReadOnly(readOnly);
    field->setProperty("computedFieldState",state==Missing?"missing":state==Ready?"ready":"calculated");
    const char* background=state==Missing?"#FFF4E2":state==Ready?"#EAF3FF":"#E8F6F0";
    const char* border=state==Missing?"#A76100":state==Ready?"#1768B3":"#237554";
    field->setStyleSheet(QStringLiteral("QLineEdit{background:%1;color:#163A5F;border:1px solid %2;"
        "border-radius:3px;min-height:25px;padding:0 5px;font-size:14px;}"
        "QLineEdit:focus{border:2px solid %2;padding:0 4px;}")
        .arg(QString::fromLatin1(background),QString::fromLatin1(border)));
}

inline void Manual(QLineEdit* field)
{
    if(!field)return;
    field->setReadOnly(false);
    field->setProperty("computedFieldState",QVariant());
    field->setStyleSheet(QString());
}
}
