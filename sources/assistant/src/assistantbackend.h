#pragma once

#include <QObject>
#include <QString>
#include <QTimer>

class AssistantBackend : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool activeGraphic READ activeGraphic NOTIFY activeGraphicChanged)
    Q_PROPERTY(double audioLevel READ audioLevel NOTIFY audioLevelChanged)
    Q_PROPERTY(QString lastUserText READ lastUserText NOTIFY conversationChanged)
    Q_PROPERTY(QString lastAssistantText READ lastAssistantText NOTIFY conversationChanged)
    Q_PROPERTY(QString visibleAssistantText READ visibleAssistantText NOTIFY conversationChanged)
    Q_PROPERTY(bool assistantThinking READ assistantThinking NOTIFY conversationChanged)
    Q_PROPERTY(bool panelActive READ panelActive NOTIFY panelActiveChanged)

public:
    explicit AssistantBackend(QObject *parent = nullptr);

    bool activeGraphic() const { return m_activeGraphic; }
    double audioLevel() const { return m_audioLevel; }
    QString lastUserText() const { return m_lastUserText; }
    QString lastAssistantText() const { return m_lastAssistantText; }
    QString visibleAssistantText() const { return m_visibleAssistantText; }
    bool assistantThinking() const { return m_assistantThinking; }
    bool panelActive() const { return m_panelActive; }

    Q_INVOKABLE void dismissPanel();
    Q_INVOKABLE void showDemoConversation();

signals:
    void activeGraphicChanged();
    void audioLevelChanged();
    void conversationChanged();
    void panelActiveChanged(bool active);

private:
    void setPanelActive(bool active);

    QTimer m_levelTimer;
    bool m_activeGraphic = true;
    double m_audioLevel = 0.12;
    QString m_lastUserText = QStringLiteral("Điều chỉnh nhiệt độ trong xe");
    QString m_lastAssistantText = QStringLiteral("Đã sẵn sàng");
    QString m_visibleAssistantText =
        QStringLiteral("Giao diện trợ lý đã được tách độc lập cho Android Automotive.");
    bool m_assistantThinking = false;
    bool m_panelActive = true;
};

class AssistantUiSettings : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double lineWidth READ lineWidth CONSTANT)
    Q_PROPERTY(double alphaCenter READ alphaCenter CONSTANT)
    Q_PROPERTY(double alphaEdge READ alphaEdge CONSTANT)
    Q_PROPERTY(double fragThickness READ fragThickness CONSTANT)
    Q_PROPERTY(double fragGlow READ fragGlow CONSTANT)
    Q_PROPERTY(double brightness READ brightness CONSTANT)
    Q_PROPERTY(double normalOffset READ normalOffset CONSTANT)
    Q_PROPERTY(QString shaderColor1 READ shaderColor1 CONSTANT)
    Q_PROPERTY(QString shaderColor2 READ shaderColor2 CONSTANT)
    Q_PROPERTY(QString shaderColor3 READ shaderColor3 CONSTANT)

public:
    explicit AssistantUiSettings(QObject *parent = nullptr) : QObject(parent) {}

    double lineWidth() const { return 1.0; }
    double alphaCenter() const { return 1.0; }
    double alphaEdge() const { return 0.0; }
    double fragThickness() const { return 4.0; }
    double fragGlow() const { return 5.0; }
    double brightness() const { return 0.7; }
    double normalOffset() const { return 0.0; }
    QString shaderColor1() const { return QStringLiteral("#330099"); }
    QString shaderColor2() const { return QStringLiteral("#004DFF"); }
    QString shaderColor3() const { return QStringLiteral("#00FFFF"); }

signals:
    void settingsChanged();
};
