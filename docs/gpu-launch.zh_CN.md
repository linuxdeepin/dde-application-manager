# 单次指定 GPU 启动应用

应用管理器通过系统总线读取 `net.hadess.SwitcherooControl.GPUs`。第一版使用列表中第一张带有有效启动环境的非默认 GPU，启动器在菜单提示中显示服务提供的名称。Switcheroo 确认目标为独显时，入口显示「使用独立显卡启动」。旧版服务缺少显卡类型，以及目标为非独显时，入口显示「使用另一张显卡启动」。名称的精度取决于 Switcheroo 和本机硬件数据库。服务缺失或没有可用的非默认 GPU 时，启动器隐藏入口。

```sh
dde-am --gpu=non-default <desktop-id>
```

其他桌面组件可以读取 `org.desktopspec.ApplicationManager1.NonDefaultGPU` 的 `Name` 和 `Discrete`，并监听 `PropertiesChanged`。若通过 D-Bus 调用应用的 `Launch`，可传入 `gpuPreference=non-default`。附加 `gpuName` 可以校验菜单显示的目标仍可用。直接调用前请检查应用管理器是否提供该属性，旧版服务会忽略未知的启动参数。

普通启动将 `PrefersNonDefaultGPU=true` 作为尽力满足的提示。显式选卡会在 GPU 不可用时返回错误。对于使用 `X-Deepin-Singleton=true` 且由应用管理器跟踪到现有实例的应用，显式选卡也会返回错误。由应用自行实现且未声明的单实例机制仍可能把请求转交给已运行的进程。
