# Python 编排与 C++ 批量路径性能对比

日期：2026-12-22。测量脚本：`dev/benchmark/measure_orchestration.py`。
每种模式各串行运行一次，均为 FP32、单线程；输出目录使用临时目录，
批量和逐步路径的输出文件逐位一致。

| 算例 | 模式 | 总墙钟 (s) | 内部 total (s) | 内部 solve (s) |
|---|---|---:|---:|---:|
| b01_cart_cfspml_analytic_code | batch (`run_chunk`) | 40.739 | 40.738 | 40.067 |
| b01_cart_cfspml_analytic_code | stepped (Python 循环) | 41.124 | 41.123 | 40.481 |
| p2_acoustic_code (61x41, 101 步) | batch (`run_chunk`) | 0.527 | 0.527 | 0.03275 |
| p2_acoustic_code (61x41, 101 步) | stepped (Python 循环) | 0.534 | 0.534 | 0.04259 |

开销（stepped 相对 batch）：

- b01：墙钟 +0.385 s（+0.94%），内部 solve +0.414 s（+1.03%）。
- 小网格 `p2_acoustic_code`：墙钟 +0.0067 s（+1.28%），内部 solve
  +0.00984 s（+30.0%，绝对量约 10 ms）。

说明：按用户决定，性能数字只作记录，不设门槛，不回退架构；耗时的空间
离散、边界/PML、粘弹性、源和采样算子仍在 C++，Python 只负责时间步、
RK 阶段和输出块编排。
