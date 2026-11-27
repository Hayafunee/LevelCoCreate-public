# LevelCoCreate

LevelCoCreate 是一个面向 Unreal Engine 的运行时关卡共创项目。它的目标是让关卡策划在 Play In Editor（PIE）中边试玩边调整白盒，通过本地 MCP 查询和编辑显式注册的 Actor。

LevelCoCreate is an early-stage Unreal Engine project for editing registered blockout actors through a local MCP client while playtesting in PIE. The first target is Unreal Engine 5.7 on Windows.

## 当前进度

仓库目前包含设计、接口协议和验收方案。插件与 MCP 桥仍在规划与实现准备阶段，当前没有可安装版本。首个里程碑与验收条件见[开发路线](docs/01-范围与路线.md)。

| 阶段 | 可验证目标 |
| --- | --- |
| M0 · 会话发现 | 通过 MCP 查询 PIE 会话，验证进入、退出和重开时的生命周期 |
| M1 · 白盒调整 | 选中一个方块，沿世界 Z 轴先抬高 50 cm，再对同一实体抬高 10 cm，回读确认累计位移 60 cm |
| 后续 · 空间生成 | 在运行中的测试场景验证房间、门洞、走廊和楼梯的布局生成及局部修改 |

## 文档

- [功能范围与路线](docs/01-范围与路线.md)
- [架构与协议](docs/02-技术与协议.md)
- [Windows 执行与验收](docs/03-PC执行与验收.md)
- [开发参考](docs/04-开发参考.md)
- [报告问题与参与开发](CONTRIBUTING.md)

仓库当前尚未声明开源许可证。代码复用和再分发请以仓库后续发布的许可证为准。
