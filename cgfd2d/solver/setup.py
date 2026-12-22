"""Grid, metric, and medium setup helpers."""

from __future__ import annotations

import warnings

from .. import _core
from .. import grid as grid_mod

from ..config.models import SimulationConfig
from ..config.schema import MEDIUM_KINDS, VISCO_KINDS
from .inputs import SolverInputs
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


_MEDIUM_BASE_COMPONENTS = {
    MEDIUM_KINDS["acoustic_iso"]: ("rho", "kappa"),
    MEDIUM_KINDS["elastic_iso"]: ("rho", "lambda", "mu"),
    MEDIUM_KINDS["elastic_vti"]: ("rho", "c11", "c13", "c33", "c55"),
    MEDIUM_KINDS["elastic_aniso"]: (
        "rho", "c11", "c13", "c15", "c33", "c35", "c55"
    ),
    MEDIUM_KINDS["viscoelastic_iso"]: ("rho", "lambda", "mu"),
}


def medium_component_names(kind: int, visco_kind: int,
                           nmaxwell: int):
    try:
        names = list(_MEDIUM_BASE_COMPONENTS[kind])
    except KeyError:
        raise ValueError(f"Unsupported medium kind: {kind}") from None
    if kind == MEDIUM_KINDS["viscoelastic_iso"]:
        if visco_kind == VISCO_KINDS["gmb"]:
            names += ["Qp", "Qs"]
            for n in range(nmaxwell):
                names += [f"Ylam{n + 1}", f"Ymu{n + 1}"]
        else:
            names.append("Qs")
    return names


def prepare_medium(cfg: SimulationConfig, inputs: SolverInputs,
                   verbose: int = 1) -> _core.Medium:
    ni, nk = cfg.grid.shape
    log_info("allocate media vars ...", verbose)
    med_cfg = cfg.medium
    visco_cfg = med_cfg.viscoelastic
    medium_kind = int(med_cfg.kind)
    if visco_cfg is not None:
        visco_kind = int(visco_cfg.kind)
        nmaxwell = int(visco_cfg.number_of_maxwell)
        qs_freq = float(visco_cfg.Qs_freq)
        refer_freq = float(visco_cfg.reference_frequency)
        min_freq = float(visco_cfg.min_frequency)
        max_freq = float(visco_cfg.max_frequency)
    else:
        visco_kind = 0
        nmaxwell = 0
        qs_freq = 0.0
        refer_freq = 0.0
        min_freq = 0.0
        max_freq = 0.0
    way = med_cfg.input
    log_detail(
        f"medium: type={med_cfg.type}, kind={medium_kind}, input={way}, "
        f"equivalent_method={med_cfg.equivalent_method}",
        verbose,
    )
    if visco_cfg is not None:
        log_detail(
            f"viscoelastic: type={visco_cfg.type}, "
            f"Qs_freq={qs_freq:g}, nmaxwell={nmaxwell}",
            verbose,
        )
    params = {
        "kind": medium_kind,
        "visco_kind": visco_kind,
        "nmaxwell": nmaxwell,
        "Qs_freq": qs_freq,
        "refer_freq": refer_freq,
        "min_freq": min_freq,
        "max_freq": max_freq,
        "input": way,
        "equivalent_method": med_cfg.equivalent_method,
    }
    if way == "code":
        log_info("generate simple medium in code ...", verbose)
    elif way == "import":
        log_info("import discrete medium file ...", verbose)
        names = medium_component_names(medium_kind, visco_kind, nmaxwell)
        params["components"] = io_netcdf.read_media_components(
            med_cfg.directory, names
        )
    elif way == "grid":
        log_info("read and discretize grid medium file ...", verbose)
        grid_model = media_io.parse_grid_file(
            med_cfg.grid_file, float(inputs.xmin), float(inputs.xmax)
        )
        if (med_cfg.equivalent_method in ("har", "ari")
                and int(grid_model["NL"]) < 2):
            warnings.warn(
                f"medium.equivalent_method '{med_cfg.equivalent_method}': "
                f"grid media file has {int(grid_model['NL'])} layer(s) and no "
                "interface between layers; no averaging will be applied",
                RuntimeWarning,
                stacklevel=2,
            )
        params["grid_model"] = grid_model
    elif way == "layer":
        raise ValueError(
            "medium.input 'layer' is no longer supported by the simulation; "
            "convert the .md2lay file with 'cgfd2d-prepare-medium layer'"
        )
    else:
        raise ValueError(f"Unsupported medium input: {way}")

    md = _core.build_medium(inputs, params)
    if cfg.output.export_medium:
        log_info("export discrete medium to file ...", verbose)
        components = md.export()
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
