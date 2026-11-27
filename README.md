# LevelCoCreate

在 Unreal Editor 里边试玩边改关卡文案。LevelCoCreate 0.1.0 提供一个 PIE 实时文本面板，可预览场景标牌和接入组件的 UMG 文案。首个目标环境为 Windows + UE 5.7。

LevelCoCreate is a source plugin for changing opted-in text in Unreal Editor during a Play In Editor (PIE) session. It includes an editor tab, optional Text Render binding, and a Blueprint API for UI text.

## 安装

1. 从 GitHub 选择 **Code → Download ZIP**，解压后把 `Plugins/LevelCoCreate` 整个目录复制到目标项目的 `Plugins` 下。
2. 用 UE 5.7 打开项目并编译源码插件。Windows 需要安装 Visual Studio C++ 工具链和 Windows SDK。如果蓝图项目无法构建源码插件，可以先用空白 C++ 项目试用，或在已有 Visual Studio 工具链的机器上按[安装指南](docs/05-实时文本.md#生成可分发插件)生成匹配版本的二进制插件。
3. 在 **Edit → Plugins** 启用 **LevelCoCreate**，按提示重启编辑器。

## 第一次试用

给测试 Actor 添加 **Level Co Create Live Text Component**，填写 **Initial Text**。如果要直接显示场景文字，在同一 Actor 添加 **Text Render** 组件，并在 **Text Render Component Name** 填入它的名称。

打开 **Window → LevelCoCreate Live Text**，进入 PIE，点击 **Refresh Targets**，选择对应的 PIE 对象。修改文本后点击 **Apply to PIE**，当前实例会更新。点击 **Reset to Initial** 恢复初始文案。结束 PIE 后预览改动随会话结束。

## 文档

- [实时文本的接入、构建与验收](docs/05-实时文本.md)
- [功能范围与路线](docs/01-范围与路线.md)
- [架构与协议草案](docs/02-技术与协议.md)
- [开发参考](docs/04-开发参考.md)
- [贡献指南](CONTRIBUTING.md)

当前交付为源代码，Windows UE 5.7 编译和真实 PIE 验收待执行。MCP 桥、白盒变换和资源写回仍在开发路线中。

项目采用 [MIT 许可证](LICENSE)。
