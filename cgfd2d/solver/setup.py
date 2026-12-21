"""Grid, metric, and medium setup helpers."""

from __future__ import annotations

from .. import _core
from .. import grid as grid_mod

from ..config.models import SimulationConfig
from ..io import media as media_io
from ..io import netcdf as io_netcdf
from .progress import log_detail, log_diagnostic, log_info


def prepare_grid(cfg: SimulationConfig, verbose: int = 1) -> grid_mod.Grid:
    ni, nk = cfg.grid.shape
    log_info("allocate grid vars ...", verbose)
    grid_cfg = cfg.grid
    if grid_cfg.type == "cartesian":
        log_info("generate cartesian grid in code ...", verbose)
        dx, dz = grid_cfg.spacing
        x0, z0 = grid_cfg.origin
        gd = grid_mod.generate_cartesian(ni, nk, dx, dz, x0, z0)
    else:
        log_info("import grid vars ...", verbose)
        x, z = io_netcdf.read_coord_file(grid_cfg.directory)
        if x.shape != (nk, ni) or z.shape != (nk, ni):
            raise ValueError(
                f"Imported coord shape {tuple(x.shape)}/{tuple(z.shape)} "
                f"does not match grid (nk, ni)=({nk}, {ni})"
            )
        gd = grid_mod.import_coords(ni, nk, x, z)
    log_detail(
        f"grid: type={grid_cfg.type}, shape=({ni},{nk}), "
        f"total_shape=({gd.nx},{gd.nz}), bounds="
        f"x[{float(gd.xmin):g},{float(gd.xmax):g}] "
        f"z[{float(gd.zmin):g},{float(gd.zmax):g}]",
        verbose,
    )
    log_diagnostic(
        f"grid export: enabled={cfg.output.export_grid}, "
        f"directory={cfg.output.grid_directory}",
        verbose,
    )

    if cfg.output.export_grid:
        log_info("export coord to file ...", verbose)
        io_netcdf.write_coord_file(
            cfg.output.grid_directory,
            grid_mod.export_coord_x(gd),
            grid_mod.export_coord_z(gd),
            ni,
            nk,
        )
    else:
        log_info("do not export coord", verbose)
    return gd


def prepare_metric(cfg: SimulationConfig, gd: grid_mod.Grid,
                   fd_tables=None, verbose: int = 1) -> None:
    ni, nk = cfg.grid.shape
    metric_cfg = cfg.metric
    log_info("prepare metric ...", verbose)
    log_detail(
        f"metric: type={metric_cfg.type}, "
        f"directory={metric_cfg.directory or '<none>'}",
        verbose,
    )
    log_diagnostic(
        f"metric export: enabled={cfg.output.export_metric}, "
        f"directory={cfg.output.grid_directory}",
        verbose,
    )
    if metric_cfg.type == "calculate":
        log_info("calculate metrics ...", verbose)
        if fd_tables is not None:
            grid_mod.calc_metric(
                gd, fd_tables.fdc_coef, fd_tables.fdc_indx
            )
        else:
            grid_mod.calc_metric(gd)
    else:
        log_info("import metric file ...", verbose)
        metric = io_netcdf.read_metric_file(metric_cfg.directory)
        grid_mod.import_metric(gd, metric)

    if cfg.output.export_metric:
        log_info("export metric to file ...", verbose)
        io_netcdf.write_metric_file(
            cfg.output.grid_directory,
            grid_mod.export_metric(gd),
            ni,
            nk,
        )
    else:
        log_info("do not export metric", verbose)


def prepare_medium(cfg: SimulationConfig, gd: grid_mod.Grid,
                   verbose: int = 1) -> _core.Medium:
    ni, nk = cfg.grid.shape
    log_info("allocate media vars ...", verbose)
    med_cfg = cfg.medium
    visco_cfg = med_cfg.viscoelastic
    medium_kind = int(med_cfg.kind)
    visco_kind = int(visco_cfg.kind) if visco_cfg is not None else 0
    nmaxwell = int(visco_cfg.number_of_maxwell) if visco_cfg is not None else 0
    md = _core.Medium(gd.cpp, medium_kind, visco_kind, nmaxwell)
    if medium_kind == 5:
        md.set_visco_Qs_freq(float(visco_cfg.Qs_freq))
    way = med_cfg.input
    log_detail(
        f"medium: type={med_cfg.type}, kind={medium_kind}, input={way}, "
        f"equivalent_method={med_cfg.equivalent_method}",
        verbose,
    )
    if visco_cfg is not None:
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
        comps = io_netcdf.read_media_components(med_cfg.directory, names)
        for name in names:
            arr = comps[name]
            if arr.shape != (nk, ni):
                raise ValueError(
                    f"Imported media component {name} shape {arr.shape} does "
                    f"not match ({nk},{ni})"
                )
            md.set_component_physical(gd.cpp, name, arr)
    elif way == "layer":
        log_info("read and discretize layer medium file ...", verbose)
        lm = media_io.parse_layer_file(med_cfg.layer_file)
        md.set_layer(gd.cpp, lm, med_cfg.equivalent_method)
    elif way == "grid":
        log_info("read and discretize grid medium file ...", verbose)
        gm = media_io.parse_grid_file(
            med_cfg.grid_file, float(gd.xmin), float(gd.xmax)
        )
        md.set_grid(gd.cpp, gm, med_cfg.equivalent_method)
    else:
        raise ValueError(f"Unsupported medium input: {way}")

    if medium_kind == 5 and visco_kind == 2:
        md.cal_gmb_coeffs(
            float(visco_cfg.reference_frequency),
            float(visco_cfg.min_frequency),
            float(visco_cfg.max_frequency),
        )

    if cfg.output.export_medium:
        log_info("export discrete medium to file ...", verbose)
        components = {
            name: md.export_component(name)
            for name in md.component_names()
        }
        log_diagnostic(
            f"medium components: {', '.join(components)} -> "
            f"{cfg.output.medium_directory}",
            verbose,
        )
        io_netcdf.write_media_file(
            cfg.output.medium_directory, components, ni, nk
        )
    else:
        log_info("do not export medium", verbose)
    return md
