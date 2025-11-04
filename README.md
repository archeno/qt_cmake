# Qt Upper Computer (工业现场上位机)

现代化、可扩展的 Qt 6 上位机应用。支持串口 (485)、CAN、TCP 等多协议通信，提供可插拔的解析与数据可视化组件，采用分层+接口驱动架构，方便后续复用与扩展。

## 关键特性

* 多协议通信：Serial / CAN / TCP 通过统一接口 `ICommunicationChannel`
* 自定义发送：UI 输入任意原始报文并发送
* 数据解析：解析接口 `IDataParser`，当前示例 `SimpleDelimitedParser`
* 数据分发/可视化：数据下沉接口 `IDataSink`，示例 `ChartVisualizer` 实时折线图
* 服务层：`DeviceController` 协调 Channel / Parser / Sink，集中管理生命周期
* 配置与日志：`AppConfig` + 自定义 `QLoggingCategory` 初始日志格式
* 模块化构建：每层一个静态库，清晰依赖方向，低耦合高内聚

## 运行时与构建要求

* Qt 6 (已使用模块：Core Widgets SerialPort SerialBus Network Charts)
* CMake ≥ 3.16
* C++17 编译器 (MinGW / MSYS2 或其他)
* Windows 运行需要将 Qt 的 DLL 部署到可执行目录（已集成 `windeployqt` 自动步骤）

## 目录与分层

```
include/
  comm/              通信接口与具体实现 (ICommunicationChannel + Serial/Tcp/Can)
  parser/            解析接口 (IDataParser) 与工厂 simpledelimitedparser_factory
  visualization/     数据下沉接口 (IDataSink) 与 ChartVisualizer
  service/           设备控制协调层 DeviceController
  config/            配置加载 AppConfig
  logging/           日志初始化与分类 logging.h
  ui/                主界面 MainWindow
src/
  comm/*.cpp         通信实现细节
  parser/*.cpp       解析实现细节
  visualization/*.cpp 可视化实现
  service/*.cpp      业务协调实现
  config/*.cpp       配置解析实现
  logging/*.cpp      日志初始化
  ui/*.cpp           UI 构建逻辑
main.cpp             程序入口（初始化日志 + 启动 UI）
```

## 构建（MSYS2 / MinGW 示例）

```bash
cmake -S . -B build -DCMAKE_PREFIX_PATH="/d/Qt6/6.9.3/mingw_64"
cmake --build build -j8
./build/QtUpperComputer.exe
```

若首次运行缺少 Qt6*.dll：

* 确认 Qt bin 目录在 `CMAKE_PREFIX_PATH` 或 PATH 中
* 或手动执行：
  ```bash
  /d/Qt6/6.9.3/mingw_64/bin/windeployqt.exe build/QtUpperComputer.exe --no-translations --compiler-runtime
  ```

### 手动调试查找 windeployqt

启用：`-DCMAKE_FIND_DEBUG_MODE=1` 查看 `find_program` 搜索路径。

## 运行使用

1. 选择通信类型：Serial / TCP / CAN
2. 填写参数：
   * Serial: `COM3,115200`
   * TCP: `192.168.0.10:502`
   * CAN: `can0`
3. Connect 连接设备
4. 在发送框输入原始数据（示例：`A,B,C`）点击 Send
5. 解析结果：文本区显示原始 / 图表实时绘制 `field0` 数值（若是数字字符串）

## 扩展指南

### 1. 新增通信协议 (例如 Modbus RTU 包装)
1. 创建头文件 `include/comm/modbuschannel.h`：继承 `ICommunicationChannel`，添加必要的打开参数格式说明。
2. 创建实现 `src/comm/modbuschannel.cpp`，处理 open/close/send/readyRead。
3. 在 `communicationfactory.cpp` 中加入枚举分支，或改造成注册表模式。
4. 将新头/源加入 `src/CMakeLists.txt` 的 `comm` 库源列表。

接口要点：
```
bool open(const QString& spec) override;
bool send(const QByteArray& data) override;
signals: dataReceived(QByteArray)
```

### 2. 新增解析器
1. 新建 `src/parser/myparser.cpp`，实现类 `MyParser : public IDataParser`。
2. 实现 `QVariantMap parse(const QByteArray&)` 返回键值。
3. 提供工厂函数：`extern "C" IDataParser* createMyParser(QObject* parent);`
4. 在 UI 或配置中选择加载对应工厂。

### 3. 新增数据可视化/下沉
1. 创建 `MySink : public IDataSink`，实现 `void onData(const QVariantMap&)`。
2. 在 `DeviceController::addSink()` 使用前添加实例。
3. 可将 `MySink` 组合到 UI：窗口中加入其提供的 QWidget/输出区。

### 4. 插件化（后续可选）
可将解析与可视化改成动态库 + `QLibrary` 按名称加载；保持 `extern "C"` 工厂函数不变。

## 依赖与耦合方向

* comm 依赖：Qt Core + 对应底层模块 (SerialPort / SerialBus / Network)
* parser 仅依赖 Qt Core
* visualization 依赖 Qt Core + Qt Charts
* service 依赖 comm/parser/visualization（不反向依赖）
* ui 依赖 service + Qt Widgets
* logging/config 提供横切支持

保持从下层到上层单向引用，避免环状依赖，方便后续拆分或替换某一模块。

## 质量与后续增强建议

* 单元测试：使用 Qt Test 针对 `SimpleDelimitedParser` 和 `DeviceController` 的状态行为
* 配置集成：在 `main.cpp` 中加载 JSON（端口、默认波特率、图表刷新间隔）
* 更强的可视化：支持多曲线、缩放、历史缓存、保存数据 CSV
* 动态插件：通信/解析/可视化通过反射或注册表加载

## 常见问题 FAQ

| 问题 | 原因 | 解决 |
|------|------|------|
| vtable undefined reference | 头文件未参与 AUTOMOC | 将含 Q_OBJECT 的头加入库源列表 (已修复) |
| 运行缺少 Qt6Widgets.dll | 未部署 Qt DLL | 确认执行 windeployqt 或设置 PATH |
| CAN 设备无法打开 | 驱动或插件缺失 | 安装对应 CAN 插件/驱动，检查 `QCanBus::instance()->plugins()` |

## License

待补充（可选：MIT / Apache-2.0 等）；默认请在根目录添加 LICENSE 文件。

---
本 README 描述的是当前分层重构后的架构，旧的单文件 `communicationhandler` / `dataparser` / `datavisualizer` 已移除。