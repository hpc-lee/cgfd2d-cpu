"""Grid, metric, medium, and source setup helpers."""

from __future__ import annotations

from typing import Any, Dict

import cgfd2d_cpu as cpu

from ..io import media as media_io
from ..io import netcdf as io_netcdf
from .time import _log


def prepare_grid(cfg: Dict[str, Any], verbose: bool = True) -> cpu.Grid:
    ni = int(cfg["ni"])
    nk = int(cfg["nk"])

    _log(verbose, "allocate grid vars ...")
    gd = cpu.Grid(ni, nk)
    grid_cfg = cfg["grid"]
    if grid_cfg["method"] == "cartesian":
        _log(verbose, "generate cartesian grid in code ...")
        dx, dz = grid_cfg["interval"]
        x0, z0 = grid_cfg["origin"]
        gd.generate_cartesian(dx, dz, x0, z0)
    else:
        _log(verbose, "import grid vars ...")
        x, z = io_netcdf.read_coord_file(grid_cfg["import_dir"])
        if x.shape != (nk, ni) or z.shape != (nk, ni):
            raise ValueError(
                f"Imported coord shape {x.shape}/{z.shape} does not match "
                f"grid (nk, ni)=({nk}, {ni})"
            )
        gd.import_coords(x, z)
    gd.set_minmax()

    if int(cfg["is_export_grid"]) == 1:
        _log(verbose, "export coord to file ...")
        io_netcdf.write_coord_file(
            cfg["grid_export_dir"],
            gd.export_coord_x(),
            gd.export_coord_z(),
            ni,
            nk,
        )
    else:
        _log(verbose, "do not export coord")

    metric_cfg = cfg["metric"]
    if metric_cfg["method"] == "calculate":
        _log(verbose, "calculate metrics ...")
        gd.calc_metric()
    else:
        _log(verbose, "import metric file ...")
        metric = io_netcdf.read_metric_file(metric_cfg["import_dir"])
        gd.import_metric(
            metric["jac"],
            metric["xi_x"],
            metric["xi_z"],
            metric["zeta_x"],
            metric["zeta_z"],
        )

    if int(cfg["is_export_metric"]) == 1:
        _log(verbose, "export metric to file ...")
        io_netcdf.write_metric_file(
            cfg["grid_export_dir"],
            {
                "jac": gd.export_metric_jac(),
                "xi_x": gd.export_metric_xi_x(),
                "xi_z": gd.export_metric_xi_z(),
                "zeta_x": gd.export_metric_zeta_x(),
                "zeta_z": gd.export_metric_zeta_z(),
            },
            ni,
            nk,
        )
    else:
        _log(verbose, "do not export metric")
    return gd


def prepare_medium(cfg: Dict[str, Any], gd: cpu.Grid,
                   verbose: bool = True) -> cpu.Medium:
    ni = int(cfg["ni"])
    nk = int(cfg["nk"])
    _log(verbose, "allocate media vars ...")
    med_cfg = cfg["medium"]
    visco_cfg = cfg.get("visco_config", {})
    medium_kind = int(med_cfg["kind"])
    visco_kind = int(med_cfg.get("visco_kind", 0))
    nmaxwell = int(med_cfg.get("nmaxwell", 0))
    md = cpu.Medium(gd, medium_kind, visco_kind, nmaxwell)
    if medium_kind == 5:
        md.set_visco_Qs_freq(float(visco_cfg.get("Qs_freq", 0.0)))
    way = med_cfg["input_way"]
    if way == "code":
        _log(verbose, "generate simple medium in code ...")
        md.set_code()
    elif way == "import":
        _log(verbose, "import discrete medium file ...")
        names = list(md.component_names())
        comps = io_netcdf.read_media_components(
            med_cfg["import_dir"], names
        )
        for name in names:
            arr = comps[name]
            if arr.shape != (nk, ni):
                raise ValueError(
                    f"Imported media component {name} shape {arr.shape} does "
                    f"not match ({nk},{ni})"
                )
            md.set_component_physical(gd, name, arr)
    elif way == "infile_layer":
        _log(verbose, "read and discretize layer medium file ...")
        lm = media_io.parse_layer_file(med_cfg["infile_layer"])
        md.set_layer(
            gd, lm, med_cfg.get("equivalent_medium_method", "loc")
        )
    elif way == "infile_grid":
        _log(verbose, "read and discretize grid medium file ...")
        gm = media_io.parse_grid_file(
            med_cfg["infile_grid"], float(gd.xmin), float(gd.xmax)
        )
        md.set_grid(
            gd, gm, med_cfg.get("equivalent_medium_method", "loc")
        )
    else:
        raise ValueError(f"Unsupported medium input_way: {way}")

    if medium_kind == 5 and visco_kind == 2:
        md.cal_gmb_coeffs(
            float(visco_cfg.get("refer_freq", 0.0)),
            float(visco_cfg.get("min_freq", 0.0)),
            float(visco_cfg.get("max_freq", 0.0)),
        )

    if int(cfg["is_export_media"]) == 1:
        _log(verbose, "export discrete medium to file ...")
        components = {
            name: md.export_component(name)
            for name in md.component_names()
        }
        io_netcdf.write_media_file(
            cfg["media_export_dir"], components, ni, nk
        )
    else:
        _log(verbose, "do not export medium")
    return md
