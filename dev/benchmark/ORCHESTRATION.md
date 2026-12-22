# Python 编排与 C++ 批量路径性能对比

日期：2026-12-22。测量脚本：`dev/benchmark/measure_orchestration.py`。
每种模式各串行运行一次，均为 FP32、单线程；输出目录使用临时目录，
批量和逐步路径的输出文件逐位一致。

| 算例 | 模式 | 总墙钟 (s) | 内部 total (s) | 内部 solve (s) |
|---|---|---:|---:|---:|
| b01_cart_cfspml_analytic_code | batch (`run_chunk`) | 39.372 | 39.371 | 38.755 |
| b01_cart_cfspml_analytic_code | stepped (Python 循环) | 39.720 | 39.720 | 39.120 |
| p2_acoustic_code (61x41, 101 步) | batch (`run_chunk`) | 0.526 | 0.526 | 0.0330 |
| p2_acoustic_code (61x41, 101 步) | stepped (Python 循环) | 0.525 | 0.525 | 0.0431 |

开销（stepped 相对 batch）：

- b01：墙钟 +0.348 s（+0.88%），内部 solve +0.365 s（+0.94%）。
- 小网格 `p2_acoustic_code`：内部 solve +0.0101 s（+30.6%，绝对量约
  10 ms）；墙钟 -0.0015 s（-0.29%，被预处理耗时和测量噪声主导，绝对量
  可忽略）。

说明：按用户决定，性能数字只作记录，不设门槛，不回退架构；耗时的空间
离散、边界/PML 和采样算子仍在 C++，Python 只负责时间步、RK 阶段和输出
块编排。
