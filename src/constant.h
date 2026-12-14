// SPDX-FileCopyrightText: 2023 - 2026 UnionTech Software Technology Co., Ltd.
//
// SPDX-License-Identifier: LGPL-3.0-or-later

#ifndef CONSTANT_H
#define CONSTANT_H

#include "common/constant.h"
#include <QStringView>

constexpr static auto &SystemdPropInterfaceName = u"org.freedesktop.DBus.Properties";
constexpr static auto &SystemdUnitInterfaceName = u"org.freedesktop.systemd1.Unit";
constexpr static auto &SystemdServiceInterfaceName = u"org.freedesktop.systemd1.Service";
constexpr static auto &DDEApplicationManager1ServiceName =
#ifdef DDE_AM_USE_DEBUG_DBUS_NAME
    u"org.desktopspec.debug.ApplicationManager1";
#else
    u"org.desktopspec.ApplicationManager1";
#endif

constexpr static auto &DDEApplicationManager1ObjectPath = u"/org/desktopspec/ApplicationManager1";
constexpr static auto &DDEApplicationManager1JobManager1ObjectPath = u"/org/desktopspec/ApplicationManager1/JobManager1";
constexpr static auto &DDEApplicationManager1MimeManager1ObjectPath = u"/org/desktopspec/ApplicationManager1/MimeManager1";
constexpr static auto &DesktopFileEntryKey = u"Desktop Entry";
constexpr static auto &DesktopFileActionKey = u"Desktop Action ";
constexpr static auto &DesktopFileDefaultKeyLocale = u"default";
constexpr static auto &DesktopDefault = u"default";

constexpr static auto &ApplicationManagerServerDBusName =
#ifdef DDE_AM_USE_DEBUG_DBUS_NAME
    u"deepin_application_manager_debug_server_bus";
#else
    u"deepin_application_manager_server_bus";
#endif

constexpr static auto &ApplicationManagerDestDBusName =
#ifdef DDE_AM_USE_DEBUG_DBUS_NAME
    u"deepin_application_manager_debug_dest_bus";
#else
    u"deepin_application_manager_dest_bus";
#endif

constexpr static auto &ObjectManagerInterface = u"org.desktopspec.DBus.ObjectManager";
constexpr static auto &JobManager1Interface = u"org.desktopspec.JobManager1";
constexpr static auto &JobInterface = u"org.desktopspec.JobManager1.Job";
constexpr static auto &ApplicationManager1Interface = u"org.desktopspec.ApplicationManager1";
constexpr static auto &InstanceInterface = u"org.desktopspec.ApplicationManager1.Instance";
constexpr static auto &ApplicationInterface = u"org.desktopspec.ApplicationManager1.Application";
constexpr static auto &MimeManager1Interface = u"org.desktopspec.MimeManager1";

constexpr static auto &systemdOption = u"systemd";
constexpr static auto &splitOption = u"split";
constexpr static auto &AppExecOption = u"appExec";

constexpr static auto STORAGE_VERSION = 0;
constexpr static auto &ApplicationPropertiesGroup = u"Application Properties";
constexpr static auto &LastLaunchedTime = u"LastLaunchedTime";
constexpr static auto &Environ = u"Environ";
constexpr static auto &LaunchedTimes = u"LaunchedTimes";
constexpr static auto &InstalledTime = u"InstalledTime";

constexpr static auto &ApplicationManagerHookDir = u"/deepin/dde-application-manager/hooks.d";

constexpr static auto &ApplicationManagerToolsConfig = u"org.deepin.dde.am";

constexpr static auto &ApplicationManagerConfig = u"org.deepin.dde.application-manager";
constexpr static auto &ApplicationOverrideConfigResource = u"org.deepin.dde.am.appoverride";
constexpr static auto &AppExtraEnvironments = u"appExtraEnvironments";
constexpr static auto &AppEnvironmentsBlacklist = u"appEnvironmentsBlacklist";
constexpr static auto &AppThpMode = u"thpMode";
constexpr static auto &SkipEventAppIds = u"skipEventAppIds";

constexpr static auto &CompatibilityConfigFilePath = u"/var/lib/compatible/compatibleDesktop.json";

constexpr auto desktopSuffix = QStringView{u".desktop"};

constexpr static auto &DesktopEntryType = u"Type";
constexpr static auto &DesktopEntryName = u"Name";
constexpr static auto &DesktopEntryGenericName = u"GenericName";
constexpr static auto &DesktopEntryIcon = u"Icon";
constexpr static auto &DesktopEntryTryExec = u"TryExec";
constexpr static auto &DesktopEntryActions = u"Actions";
constexpr static auto &DesktopEntryActionName = u"ActionName";
constexpr static auto &DesktopEntryOnlyShowIn = u"OnlyShowIn";
constexpr static auto &DesktopEntryNotShowIn = u"NotShowIn";
constexpr static auto &DesktopEntryURL = u"URL";
constexpr static auto &DesktopEntryLink = u"Link";
constexpr static auto &DesktopEntryComment = u"Comment";
constexpr static auto &DesktopEntryKeywords = u"Keywords";
constexpr static auto &DesktopEntryXDeepinCreateBy = u"X-Deepin-CreateBy";
constexpr static auto &DesktopEntryXDeepinGenerateSource = u"X-Deepin-GenerateSource";
constexpr static auto &DesktopEntryXDeepinSingleton = u"X-Deepin-Singleton";
constexpr static auto &DesktopEntryHidden = u"Hidden";
constexpr static auto &DesktopEntryExec = u"Exec";
constexpr static auto &DesktopEntryEnv = u"Env";

constexpr static auto &SystemdKill = u"Kill";
constexpr static auto &SystemdEnvironment = u"Environment";
constexpr static auto &SystemdGet = u"Get";
constexpr static auto &SystemdListUnitsByPatterns = u"ListUnitsByPatterns";

constexpr static auto &MimeappsList = u"mimeapps.list";
constexpr static auto &MimeinfoCache = u"mimeinfo.cache";
constexpr static auto &MimeappsDesktopSuffix = u"-mimeapps.list";

constexpr static auto &BuiltInAutostartOption = u"_autostart";
constexpr static auto &EnvOption = u"env"; // for dbus option
constexpr static auto &EnvKey = u"env"; // for config
constexpr static auto &UnsetEnvKey = u"unsetEnv";
constexpr static auto &ExtraArgsOption = u"_extraArgs";

constexpr static auto &DesktopDDE = u"DDE";
constexpr static auto &DesktopDeepin = u"deepin";

// Environment variables allowed to be passed through from caller-provided
// environments. Only variables in this whitelist are accepted; all others
// are filtered out to prevent injection of unknown variables.
constexpr static const char *kAllowedEnvWhitelist[] = {
    "__NV_PRIME_RENDER_OFFLOAD",
    "__GLX_VENDOR_LIBRARY_NAME",
    "__VK_LAYER_NV_optimus",
    "DRI_PRIME",
    "XDG_ACTIVATION_TOKEN",
};

#endif
