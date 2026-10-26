# VoltDuo
VoltDuo: an energy-storage dual-core controller learning bench — DSP power loop (C2000→HX2000) × RT-Thread management core × PC EMS-lite/BMS simulator, with quantified acceptance tests

本工程的目录结构
VoltDuo/
├── dsp/        # 控制核：C2000→HX2000 CCS 工程（C）
├── mgr/        # 管理核：APM32F407/GD32H7 + RT-Thread（C）
├── ems/        # PC 端：EMS-lite + BMS 模拟器 + 电表模拟（Python）
├── common/     # 核间帧协议等跨端共享定义（单一事实来源）
├── docs/       # 架构图、接口文档、技术报告
└── tools/      # 验收测试与抓包分析脚本

