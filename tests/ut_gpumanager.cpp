// SPDX-FileCopyrightText: 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#include "dbus/gpumanager.h"
#include <gtest/gtest.h>

using namespace Qt::StringLiterals;

TEST(GpuManager, RequiresDefaultAndUsableAlternate)
{
    const QVariantMap integrated{{u"Name"_s, u"Integrated"_s}, {u"Default"_s, true}};
    const QVariantMap malformed{{u"Name"_s, u"Incomplete"_s},
                                {u"Default"_s, false},
                                {u"Environment"_s, QStringList{u"DRI_PRIME"_s}}};
    const QVariantMap alternate{{u"Name"_s, u"Alternate"_s},
                                {u"Default"_s, false},
                                {u"Environment"_s, QStringList{u"DRI_PRIME"_s, u"pci-0000_04_00_0"_s}}};
    EXPECT_TRUE(LaunchGpu::select({}).name.isEmpty());
    EXPECT_TRUE(LaunchGpu::select({integrated}).name.isEmpty());
    EXPECT_TRUE(LaunchGpu::select({alternate}).name.isEmpty());
    EXPECT_TRUE(LaunchGpu::select({integrated, malformed}).name.isEmpty());
    EXPECT_EQ(LaunchGpu::select({integrated, malformed, alternate}).name, u"Alternate"_s);
}

TEST(GpuManager, SelectsByDefaultFlagAcrossDrivers)
{
    const QVariantMap bootGpu{{u"Name"_s, u"Boot GPU"_s}, {u"Default"_s, true}, {u"Discrete"_s, true}};
    const struct
    {
        QString name;
        QStringList environmentPairs;
        QStringList assignments;
        QVariant discrete;
    } cases[] = {
        {u"NVIDIA Corporation"_s, {u"__NV_PRIME_RENDER_OFFLOAD"_s, u"1"_s, u"__GLX_VENDOR_LIBRARY_NAME"_s, u"nvidia"_s},
         {u"__NV_PRIME_RENDER_OFFLOAD=1"_s, u"__GLX_VENDOR_LIBRARY_NAME=nvidia"_s}, {}},
        {u"AMD Radeon RX 7600"_s, {u"DRI_PRIME"_s, u"pci-0000_03_00_0"_s, u"VK_LOADER_DRIVERS_SELECT"_s, u"*radeon*"_s},
         {u"DRI_PRIME=pci-0000_03_00_0"_s, u"VK_LOADER_DRIVERS_SELECT=*radeon*"_s}, true},
        {u"Intel Graphics"_s, {u"DRI_PRIME"_s, u"pci-0000_00_02_0"_s}, {u"DRI_PRIME=pci-0000_00_02_0"_s}, false},
        {u"Unknown Graphics Controller"_s, {u"DRI_PRIME"_s, u"platform-example-gpu"_s},
         {u"DRI_PRIME=platform-example-gpu"_s}, {}},
    };
    for (const auto &test : cases) {
        SCOPED_TRACE(test.name.toStdString());
        QVariantMap alternate{{u"Name"_s, test.name}, {u"Default"_s, false}, {u"Environment"_s, test.environmentPairs}};
        if (test.discrete.isValid())
            alternate.insert(u"Discrete"_s, test.discrete);
        const auto selected = LaunchGpu::select({alternate, bootGpu});
        EXPECT_EQ(selected.name, test.name);
        EXPECT_EQ(selected.environment, test.assignments);
        EXPECT_EQ(selected.discrete, test.discrete.toBool());
    }
}

TEST(GpuManager, KeepsLiteralValuesAndExistingLaunchOptions)
{
    const LaunchGpu gpu{u"Alternate"_s, {u"DRI_PRIME=$literal value;with=equals"_s, u"OTHER_GPU_SETTING=1"_s}};
    QVariantMap options{
        {u"env"_s, QStringList{u"XDG_ACTIVATION_TOKEN=token"_s, u"DRI_PRIME=old"_s, u"QT_SCALE_FACTOR=1"_s}},
        {u"unsetEnv"_s, QStringList{u"OTHER_GPU_SETTING"_s}}
    };

    gpu.apply(options);

    const QStringList expected{u"XDG_ACTIVATION_TOKEN=token"_s, u"QT_SCALE_FACTOR=1"_s, gpu.environment.first()};
    EXPECT_EQ(options.value(u"env"_s).toStringList(), expected);
    EXPECT_EQ(options.value(u"unsetEnv"_s).toStringList(), QStringList{u"OTHER_GPU_SETTING"_s});
}
