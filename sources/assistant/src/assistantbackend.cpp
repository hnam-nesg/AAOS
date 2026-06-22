#include "assistantbackend.h"

#include <QDateTime>
#include <QtMath>

AssistantBackend::AssistantBackend(QObject *parent)
    : QObject(parent)
{
    m_levelTimer.setInterval(80);
    connect(&m_levelTimer, &QTimer::timeout, this, [this]() {
        const double phase = m_levelTimer.remainingTime() + QDateTime::currentMSecsSinceEpoch() / 90.0;
        const double next = 0.08 + 0.18 * (0.5 + 0.5 * qSin(phase));
        if (qAbs(next - m_audioLevel) > 0.002) {
            m_audioLevel = next;
            emit audioLevelChanged();
        }
    });
    m_levelTimer.start();
}

void AssistantBackend::dismissPanel()
{
    m_activeGraphic = false;
    emit activeGraphicChanged();
    setPanelActive(false);
}

void AssistantBackend::showDemoConversation()
{
    m_activeGraphic = true;
    m_lastUserText = QStringLiteral("Mở bản đồ đến Landmark 81");
    m_lastAssistantText = QStringLiteral("Đang xử lý");
    m_visibleAssistantText = QStringLiteral("Đã chuẩn bị yêu cầu điều hướng mẫu.");
    m_assistantThinking = false;
    emit activeGraphicChanged();
    emit conversationChanged();
    setPanelActive(true);
}

void AssistantBackend::setPanelActive(bool active)
{
    if (m_panelActive == active)
        return;
    m_panelActive = active;
    emit panelActiveChanged(m_panelActive);
}
