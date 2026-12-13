// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#pragma once

#include <QObject>
#include <QVariantMap>

struct LaunchGpu
{
    QString name;
    QStringList environment;
    bool discrete = false;

    static LaunchGpu select(const QList<QVariantMap> &devices);
    void apply(QVariantMap &options) const;
};

class GpuManager : public QObject
{
    Q_OBJECT
public:
    GpuManager();
    QVariantMap gpuInfo() const;
    LaunchGpu refresh();

Q_SIGNALS:
    void gpuInfoChanged();

private Q_SLOTS:
    void propertiesChanged(const QString &interface, const QVariantMap &changed, const QStringList &invalidated);

private:
    LaunchGpu m_gpu;
};
