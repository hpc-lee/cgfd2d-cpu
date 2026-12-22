# Python 编排与 C++ 批量路径性能对比

日期：2026-12-22。测量脚本：`dev/benchmark/measure_orchestration.py`。
每种模式各串行运行一次，均为 FP32、单线程；输出目录使用临时目录，
批量和逐步路径的输出文件逐位一致。按用户要求，只测 `801x401` 的
b01，不再使用小网格。

| 算例 | 模式 | 总墙钟 (s) | 内部 total (s) | 内部 solve (s) |
|---|---|---:|---:|---:|
| b01_cart_cfspml_analytic_code | batch (`run_chunk`) | 41.056 | 41.055 | 40.389 |
| b01_cart_cfspml_analytic_code | stepped (Python 循环) | 40.796 | 40.796 | 40.158 |

对比（stepped 相对 batch）：

- 墙钟 -0.260 s（-0.63%），内部 solve -0.231 s（-0.57%）。

说明：C++ 的 halo 交换接口已移除，Python 逐步路径不再每 RK 阶段调用
三个空操作的 pybind 接口，因此逐步路径与 C++ batch 路径基本持平（本次
单次测量下略快，差异在单机测量波动范围内）。耗时的空间离散、边界/PML、
粘弹性、源和采样算子仍在 C++，Python 只负责时间步、RK 阶段、输出块
编排与 `mpi4py` 通信；MPI 模式下 `--mode batch` 和 `--mode stepped`
都使用同一 Python 循环。
