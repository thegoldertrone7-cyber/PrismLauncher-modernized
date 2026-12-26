// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include <QList>
#include <QString>
#include <QStringList>

/**
 * Rule based analysis of a Minecraft log: finds known failures and says how to fix them.
 * It only reports what a rule actually matched; it never guesses.
 */
namespace LogDiagnoser {

struct Diagnosis {
    QString id;
    QString title;        ///< what is wrong
    QString explanation;  ///< why it happens
    QStringList fixes;    ///< steps, most likely first
    int line = 0;         ///< 1-based line of the evidence
    QString evidence;     ///< the log line that matched
};

QList<Diagnosis> analyze(const QString& log);

/// First line that looks like an error or exception, for logs no rule matches. Returns 0 if none.
int firstErrorLine(const QString& log, QString* text);

/// Human readable report (HTML, all log text escaped).
QString toHtml(const QString& log);

}  // namespace LogDiagnoser
