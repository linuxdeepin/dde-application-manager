// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "gpumanager.h"

#include <QDBusArgument>
#include <QDBusConnection>
#include <QDBusReply>
#include <QDBusServiceWatcher>
#include <QRegularExpression>

using namespace Qt::StringLiterals;

namespace {
const auto service = u"net.hadess.SwitcherooControl"_s;
const auto path = u"/net/hadess/SwitcherooControl"_s;
const auto properties = u"org.freedesktop.DBus.Properties"_s;
}

LaunchGpu LaunchGpu::select(const QList<QVariantMap> &devices)
{
    // Switcheroo 2.6 has no Discrete flag. Require a default and a usable alternative.
    bool hasDefault = false;
    LaunchGpu gpu;
    static const QRegularExpression variable(u"^[A-Za-z_][A-Za-z0-9_]*\\z"_s);
    for (const auto &device : devices) {
        const auto isDefault = device.value(u"Default"_s);
        if (isDefault.typeId() != QMetaType::Bool)
            continue;
        if (isDefault.toBool()) {
            hasDefault = true;
            continue;
        }
        if (!gpu.name.isEmpty())
            continue;

        const auto name = device.value(u"Name"_s).toString().trimmed();
        const auto env = device.value(u"Environment"_s).toStringList();
        if (name.isEmpty() || env.isEmpty() || env.size() % 2 != 0)
            continue;

        QStringList assignments;
        for (qsizetype i = 0; i < env.size(); i += 2) {
            if (!variable.match(env.at(i)).hasMatch() || env.at(i) == u"XDG_ACTIVATION_TOKEN" || env.at(i) == u"DSG_APP_ID") {
                assignments.clear();
                break;
            }
            assignments << env.at(i) + u'=' + env.at(i + 1);
        }
        if (!assignments.isEmpty()) {
            const auto discrete = device.value(u"Discrete"_s);
            gpu = {name, assignments, discrete.typeId() == QMetaType::Bool && discrete.toBool()};
        }
    }
    return hasDefault ? gpu : LaunchGpu{};
}

void LaunchGpu::apply(QVariantMap &options) const
{
    // Values from Switcheroo are literal key/value pairs, never shell input.
    auto env = options.value(u"env"_s).toStringList();
    const auto unset = options.value(u"unsetEnv"_s).toStringList();
    for (const auto &assignment : environment) {
        const auto key = assignment.section(u'=', 0, 0);
        if (unset.contains(key) || unset.contains(assignment))
            continue;
        const auto prefix = key + u'=';
        env.removeIf([&](const QString &item) { return item.startsWith(prefix); });
        env.append(assignment);
    }
    options.insert(u"env"_s, env);
}

GpuManager::GpuManager()
{
    auto bus = QDBusConnection::systemBus();
    auto *watcher = new QDBusServiceWatcher(service, bus, QDBusServiceWatcher::WatchForOwnerChange, this);
    connect(watcher, &QDBusServiceWatcher::serviceOwnerChanged, this, &GpuManager::refresh);
    bus.connect(service, path, properties, u"PropertiesChanged"_s, this,
                SLOT(propertiesChanged(QString,QVariantMap,QStringList)));
    refresh();
}

void GpuManager::propertiesChanged(const QString &interface, const QVariantMap &changed, const QStringList &invalidated)
{
    if (interface == service && (changed.contains(u"GPUs"_s) || invalidated.contains(u"GPUs"_s)))
        refresh();
}

QVariantMap GpuManager::gpuInfo() const
{
    if (m_gpu.name.isEmpty())
        return {};
    return {{u"Name"_s, m_gpu.name}, {u"Discrete"_s, m_gpu.discrete}};
}

LaunchGpu GpuManager::refresh()
{
    auto request = QDBusMessage::createMethodCall(service, path, properties, u"Get"_s);
    request.setAutoStartService(false);
    request << service << u"GPUs"_s;
    const QDBusReply<QDBusVariant> reply = QDBusConnection::systemBus().call(request, QDBus::Block, 500);
    LaunchGpu gpu;
    if (reply.isValid()) {
        const auto value = reply.value().variant().value<QDBusArgument>();
        if (value.currentSignature() == u"aa{sv}")
            gpu = LaunchGpu::select(qdbus_cast<QList<QVariantMap>>(value));
    }
    const bool changed = m_gpu.name != gpu.name || m_gpu.discrete != gpu.discrete;
    m_gpu = gpu;
    if (changed)
        emit gpuInfoChanged();
    return gpu;
}
