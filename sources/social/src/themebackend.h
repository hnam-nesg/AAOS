#pragma once

#include <QObject>
#include <QString>
#include <QVariant>

class ThemeBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString shellColor READ shellColor CONSTANT)
    Q_PROPERTY(QString panelColor READ panelColor CONSTANT)
    Q_PROPERTY(QString highlightColor READ highlightColor CONSTANT)
    Q_PROPERTY(QString baseColor0 READ baseColor0 CONSTANT)
    Q_PROPERTY(QString baseColor1 READ baseColor1 CONSTANT)
    Q_PROPERTY(QString baseColor2 READ baseColor2 CONSTANT)
    Q_PROPERTY(QString baseColor3 READ baseColor3 CONSTANT)
    Q_PROPERTY(QString glowColor0 READ glowColor0 CONSTANT)
    Q_PROPERTY(QString glowColor1 READ glowColor1 CONSTANT)
    Q_PROPERTY(QString glowColor2 READ glowColor2 CONSTANT)
    Q_PROPERTY(double glowAlpha0 READ glowAlpha0 CONSTANT)
    Q_PROPERTY(double glowAlpha1 READ glowAlpha1 CONSTANT)
    Q_PROPERTY(double glowAlpha2 READ glowAlpha2 CONSTANT)
    Q_PROPERTY(QString sweepColor0 READ sweepColor0 CONSTANT)
    Q_PROPERTY(QString sweepColor1 READ sweepColor1 CONSTANT)
    Q_PROPERTY(QString sweepColor2 READ sweepColor2 CONSTANT)
    Q_PROPERTY(QString sweepColor3 READ sweepColor3 CONSTANT)
    Q_PROPERTY(double sweepAlpha0 READ sweepAlpha0 CONSTANT)
    Q_PROPERTY(double sweepAlpha1 READ sweepAlpha1 CONSTANT)
    Q_PROPERTY(double sweepAlpha2 READ sweepAlpha2 CONSTANT)
    Q_PROPERTY(double sweepAlpha3 READ sweepAlpha3 CONSTANT)

public:
    explicit ThemeBackend(QObject *parent = nullptr);

    QString shellColor() const { return QStringLiteral("#05090f"); }
    QString panelColor() const { return QStringLiteral("#164263"); }
    QString highlightColor() const { return QStringLiteral("#2aa8ff"); }
    QString baseColor0() const { return QStringLiteral("#000000"); }
    QString baseColor1() const { return QStringLiteral("#050708"); }
    QString baseColor2() const { return QStringLiteral("#0b1118"); }
    QString baseColor3() const { return QStringLiteral("#040608"); }
    QString glowColor0() const { return QStringLiteral("#31b6ff"); }
    QString glowColor1() const { return QStringLiteral("#0867c7"); }
    QString glowColor2() const { return QStringLiteral("#01284f"); }
    double glowAlpha0() const { return 0.72; }
    double glowAlpha1() const { return 0.42; }
    double glowAlpha2() const { return 0.18; }
    QString sweepColor0() const { return QStringLiteral("#000000"); }
    QString sweepColor1() const { return QStringLiteral("#071a2c"); }
    QString sweepColor2() const { return QStringLiteral("#0b4f80"); }
    QString sweepColor3() const { return QStringLiteral("#02070c"); }
    double sweepAlpha0() const { return 0.05; }
    double sweepAlpha1() const { return 0.35; }
    double sweepAlpha2() const { return 0.45; }
    double sweepAlpha3() const { return 0.08; }

    Q_INVOKABLE QString rgba(const QVariant &color, double alpha) const;
};
