# 粘弹性 GMB 系数 Python/C++ 对比记录

日期：2026-12-22。按方案 7.2 第三类要求，在删除 C++ `Medium::cal_gmb_coeffs`
之前，对比原 C++ 输出与 Python `cgfd2d.gmb.compute_gmb_coefficients`：

- 算例：`p2_visco_gmb_code`、`p2_visco_gmb_import`、
  `p2_visco_gmb_ablexp`（均 `number_of_maxwell = 2`）。
- 对比项：`lambda`、`mu`、`Ylam1/Ymu1`、`Ylam2/Ymu2` 全网格（含 ghost）
  数组以及 `wl`。
- 结果：所有算例全部对比项**逐位一致**（最大绝对差 0，最大相对差 0）。
- 波形输出：67 个串行算例输出文件与修改前逐位一致；与参考结果对比
  67/67 PASS（目标 5e-5 / 上限 1e-4 未改变）。

GMB 系数只依赖运行前的介质参数和品质因子，与时间循环无耦合，因此完整
移到 Python；逐点卷积用的 `Ylam/Ymu/wl` 仍由 C++ `Medium` 持有供时间循环
算子读取。
