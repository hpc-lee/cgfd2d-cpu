"""Grid, metric, medium, and source setup helpers."""

from __future__ import annotations


import cgfd2d_cpu as cpu

from ..config.models import SimulationConfig
from ..io import media as media_io
from ..io import netcdf as io_netcdf
from .progress import log_detail, log_diagnostic, log_info


def prepare_grid(cfg: SimulationConfig,
                 verbose: int = 1) -> cpu.Grid:
    ni = int(cfg.ni)
    nk = int(cfg.nk)

    log_info("allocate grid vars ...", verbose)
    gd = cpu.Grid(ni, nk)
    grid_cfg = cfg.grid
    if grid_cfg.method == "cartesian":
        log_info("generate cartesian grid in code ...", verbose)
        dx, dz = grid_cfg.interval
        x0, z0 = grid_cfg.origin
        gd.generate_cartesian(dx, dz, x0, z0)
    else:
        log_info("import grid vars ...", verbose)
        x, z = io_netcdf.read_coord_file(grid_cfg.import_dir)
        if x.shape != (nk, ni) or z.shape != (nk, ni):
            raise ValueError(
                f"Imported coord shape {x.shape}/{z.shape} does not match "
                f"grid (nk, ni)=({nk}, {ni})"
            )
        gd.import_coords(x, z)
    gd.set_minmax()
    log_detail(
        f"grid: method={grid_cfg.method}, ni={ni}, nk={nk}, "
        f"nx={gd.nx}, nz={gd.nz}, bounds="
        f"x[{float(gd.xmin):g},{float(gd.xmax):g}] "
        f"z[{float(gd.zmin):g},{float(gd.zmax):g}]",
        verbose,
    )
    log_diagnostic(
        f"grid export: enabled={cfg.is_export_grid}, "
        f"dir={cfg.grid_export_dir}",
        verbose,
    )

    if int(cfg.is_export_grid) == 1:
        log_info("export coord to file ...", verbose)
        io_netcdf.write_coord_file(
            cfg.grid_export_dir,
            gd.export_coord_x(),
            gd.export_coord_z(),
            ni,
            nk,
        )
    else:
        log_info("do not export coord", verbose)

    metric_cfg = cfg.metric
    log_detail(
        f"metric: method={metric_cfg.method}, "
        f"import_dir={metric_cfg.import_dir or '<none>'}",
        verbose,
    )
    log_diagnostic(
        f"metric export: enabled={cfg.is_export_metric}, "
        f"dir={cfg.grid_export_dir}",
        verbose,
    )
    if metric_cfg.method == "calculate":
        log_info("calculate metrics ...", verbose)
        gd.calc_metric()
    else:
        log_info("import metric file ...", verbose)
        metric = io_netcdf.read_metric_file(metric_cfg.import_dir)
        gd.import_metric(
            metric["jac"],
            metric["xi_x"],
            metric["xi_z"],
            metric["zeta_x"],
            metric["zeta_z"],
        )

    if int(cfg.is_export_metric) == 1:
        log_info("export metric to file ...", verbose)
        io_netcdf.write_metric_file(
            cfg.grid_export_dir,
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
        log_info("do not export metric", verbose)
    return gd


def prepare_medium(cfg: SimulationConfig, gd: cpu.Grid,
                   verbose: int = 1) -> cpu.Medium:
    ni = int(cfg.ni)
    nk = int(cfg.nk)
    log_info("allocate media vars ...", verbose)
    med_cfg = cfg.medium
    visco_cfg = cfg.visco_config
    medium_kind = int(med_cfg.kind)
    visco_kind = int(med_cfg.visco_kind)
    nmaxwell = int(med_cfg.nmaxwell)
    md = cpu.Medium(gd, medium_kind, visco_kind, nmaxwell)
    if medium_kind == 5:
        md.set_visco_Qs_freq(float(visco_cfg.Qs_freq))
    way = med_cfg.input_way
    log_detail(
        f"medium: type={med_cfg.type}, kind={medium_kind}, input_way={way}, "
        f"equivalent_method={med_cfg.equivalent_medium_method}",
        verbose,
    )
    if medium_kind == 5:
        log_detail(
            f"viscoelastic: type={visco_cfg.type}, "
            f"Qs_freq={float(visco_cfg.Qs_freq):g}, "
            f"nmaxwell={int(visco_cfg.number_of_maxwell)}",
            verbose,
        )
    if way == "code":
        log_info("generate simple medium in code ...", verbose)
        md.set_code()
    elif way == "import":
        log_info("import discrete medium file ...", verbose)
        names = list(md.component_names())
        comps = io_netcdf.read_media_components(
            med_cfg.import_dir, names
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
        log_info("read and discretize layer medium file ...", verbose)
        lm = media_io.parse_layer_file(med_cfg.infile_layer)
        md.set_layer(gd, lm, med_cfg.equivalent_medium_method)
    elif way == "infile_grid":
        log_info("read and discretize grid medium file ...", verbose)
        gm = media_io.parse_grid_file(
            med_cfg.infile_grid, float(gd.xmin), float(gd.xmax)
        )
        md.set_grid(gd, gm, med_cfg.equivalent_medium_method)
    else:
        raise ValueError(f"Unsupported medium input_way: {way}")

    if medium_kind == 5 and visco_kind == 2:
        md.cal_gmb_coeffs(
            float(visco_cfg.refer_freq),
            float(visco_cfg.min_freq),
            float(visco_cfg.max_freq),
        )

    if int(cfg.is_export_media) == 1:
        log_info("export discrete medium to file ...", verbose)
        components = {
            name: md.export_component(name)
            for name in md.component_names()
        }
        log_diagnostic(
            f"medium components: {', '.join(components)} -> "
            f"{cfg.media_export_dir}",
            verbose,
        )
        io_netcdf.write_media_file(
            cfg.media_export_dir, components, ni, nk
        )
    else:
        log_info("do not export medium", verbose)
    return md
