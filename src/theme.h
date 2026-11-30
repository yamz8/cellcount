#pragma once

#include <QFileSystemWatcher>
#include <QHash>
#include <QObject>
#include <QProcess>
#include <QTimer>
#include <QVariantMap>

class QLocalSocket;

// The Omarchy palette, light or dark, and Hyprland's rounding. Tests pass a
// temp directory, a fake hyprctl, and their own event socket.
class Theme : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString accent READ accent NOTIFY changed)
    Q_PROPERTY(QString accentForeground READ accentForeground NOTIFY changed)
    Q_PROPERTY(QString background READ background NOTIFY changed)
    Q_PROPERTY(QString foreground READ foreground NOTIFY changed)
    Q_PROPERTY(QVariantMap colors READ colors NOTIFY changed)
    Q_PROPERTY(bool light READ light NOTIFY changed)
    Q_PROPERTY(int radius READ radius NOTIFY changed)
    Q_PROPERTY(int textSize READ textSize NOTIFY changed)

public:
    explicit Theme(const QString &currentDirectory = {}, QObject *parent = nullptr, const QString &hyprctl = {},
                   const QString &hyprlandEvents = {}, const QString &shellConfig = {});
    ~Theme() override;

    QString accent() const { return color("accent"); }
    QString accentForeground() const;
    QString background() const { return color("background"); }
    QString foreground() const { return color("foreground"); }
    QVariantMap colors() const;
    bool light() const { return m_light; }
    int radius() const { return m_radius; }
    int textSize() const { return m_textSize; }

    struct Palette {
        QHash<QString, QString> colors;
        bool light = false;
    };
    static Palette readThemeColors(const QString &path);
    static QString readAccent(const QString &path);

signals:
    void changed();

private:
    QString color(const QString &key) const;
    void reload();
    void refreshRounding();
    int readTextSize() const;

    QString m_directory;
    bool m_followDesktop = false;
    QString m_shellConfig;
    QHash<QString, QString> m_colors;
    bool m_light = false;
    QFileSystemWatcher m_watcher;
    QTimer m_debounce;
    QString m_hyprctl;
    int m_radius = 0;
    int m_textSize = 12;
    bool m_roundingAgain = false;
    QProcess m_roundingProcess;
    QTimer m_roundingTimeout;
    QLocalSocket *m_events = nullptr;
    QTimer m_reconnect;
    QString m_eventsPath;
};
