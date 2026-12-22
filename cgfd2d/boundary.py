"""Python boundary coefficient preparation (CFSPML, ABLEXP, free surface).

All coefficients are one-time setup data computed in Python (torch FP32 /
double formulas matching the former C++ implementation).  C++ retains only
the per-step boundary kernels and the ABLEXP damping operator.
"""

from __future__ import annotations

import math
from typing import Any, Dict

import torch

_SIDE_NAMES = (
    ("x_left", "x_right"),
    ("z_bottom", "z_top"),
)


def _t(value) -> torch.Tensor:
    return torch.tensor(float(value), dtype=torch.float32)


def _f32(value) -> float:
    return float(_t(value).item())


def _f32_op(a, b, fn) -> float:
    return float(fn(_t(a), _t(b)).item())


def _fadd(a, b):
    return _f32_op(a, b, lambda x, y: x + y)


def _fsub(a, b):
    return _f32_op(a, b, lambda x, y: x - y)


def _fmul(a, b):
    return _f32_op(a, b, lambda x, y: x * y)


def _fdiv(a, b):
    return _f32_op(a, b, lambda x, y: x / y)


def _fpow2(a):
    return _fmul(a, a)


def _fexp(a):
    return float(torch.exp(_t(a)).item())


def _side(boundary_params, idim, iside):
    d = boundary_params[_SIDE_NAMES[idim][iside]]
    return (
        int(d["pml"]),
        int(d["ablexp"]),
        int(d["free_surf"]),
        int(d["num_layers"]),
        _f32(d["alpha_max"]),
        _f32(d["beta_max"]),
        _f32(d["ref_vel"]),
    )


def _geom_len_sum(xs, zs, qni1, qni2, qnk1, qnk2, idim):
    L = 0.0
    num = 0
    if idim == 0:
        for k in range(qnk1, qnk2 + 1):
            x0 = xs[k][qni1]
            z0 = zs[k][qni1]
            for i in range(qni1 + 1, qni2 + 1):
                x1 = xs[k][i]
                z1 = zs[k][i]
                dx = x1 - x0
                dz = z1 - z0
                L += math.sqrt(dx * dx + dz * dz)
                x0 = x1
                z0 = z1
                num += 1
    else:
        for i in range(qni1, qni2 + 1):
            x0 = xs[qnk1][i]
            z0 = zs[qnk1][i]
            for k in range(qnk1 + 1, qnk2 + 1):
                x1 = xs[k][i]
                z1 = zs[k][i]
                dx = x1 - x0
                dz = z1 - z0
                L += math.sqrt(dx * dx + dz * dz)
                x0 = x1
                z0 = z1
                num += 1
    return L, num


def _geom_len(xs, zs, qni1, qni2, qnk1, qnk2, idim, active,
              parallel):
    L = 0.0
    num = 0
    if active and qni2 >= qni1 and qnk2 >= qnk1:
        L, num = _geom_len_sum(xs, zs, qni1, qni2, qnk1, qnk2, idim)
    if parallel is not None and int(getattr(parallel, "size", 1)) > 1:
        from mpi4py import MPI
        L = float(parallel.comm.allreduce(float(L), op=MPI.SUM))
        num = int(parallel.comm.allreduce(int(num), op=MPI.SUM))
    if num > 0:
        dh = _f32(L / float(num))
        if idim == 0:
            L0 = _fmul(dh, float(qni2 - qni1))
        else:
            L0 = _fmul(dh, float(qnk2 - qnk1))
    else:
        dh = 0.0
        L0 = 0.0
    return L0, dh


def _pml_R(num_lay):
    val = math.pow(
        10.0,
        -((math.log10(float(num_lay)) - 1.0) / math.log10(2.0) + 4.0),
    )
    return _f32(val)


def _pml_dmax(L, Vp, Rpp):
    conspd = _f32(2.0)
    val = (
        -float(Vp) / (2.0 * float(L)) * math.log(float(Rpp))
        * (float(conspd) + 1.0)
    )
    return _f32(val)


def _pml_d(x, L, dmax):
    if x < 0.0:
        return 0.0
    ratio = _fdiv(x, L)
    val = float(dmax) * math.pow(ratio, float(_f32(2.0)))
    return _f32(val)


def _pml_a(x, L, amax):
    if x < 0.0:
        return 0.0
    ratio = _fdiv(x, L)
    val = float(amax) * (1.0 - math.pow(ratio, float(_f32(1.0))))
    return _f32(val)


def _pml_b(x, L, bmax):
    if x < 0.0:
        return 1.0
    ratio = _fdiv(x, L)
    val = 1.0 + (float(bmax) - 1.0) * math.pow(
        ratio, float(_f32(2.0))
    )
    return _f32(val)


def _ablexp_alpha(vel, dt, num_lay, dh):
    length = _fmul(float(num_lay), dh)
    num_step = int(_fdiv(_fdiv(length, vel), dt))
    total = 0.0
    for n in range(num_step):
        base = _fdiv(_fmul(_fmul(float(n), dt), vel), length)
        total = _fadd(total, _fpow2(base))
    return _f32(0.6 / float(total))


def _ablexp_masks(indices, vel, dt, num_lay, dh):
    """Return mask values for a sequence of integer distance indices."""
    alpha = _ablexp_alpha(vel, dt, num_lay, dh)
    vals = []
    for i in indices:
        ratio = _fdiv(float(i), float(num_lay))
        vals.append(_f32(math.exp(float(_fmul(-alpha, _fpow2(ratio))))))
    return torch.tensor(vals, dtype=torch.float32)


def _free_surface_matrix(inputs, md, nx):
    """Compute vecVx2Vz/vecA for the top physical row (elastic media)."""
    comps = md.export()
    if "kappa" in comps:
        return (
            torch.zeros(nx * 4, dtype=torch.float32),
            torch.zeros(nx * 4, dtype=torch.float32),
        )
    ni1, ni2, nk2 = inputs.ni1, inputs.ni2, inputs.nk2
    xi_x = inputs.xi_x[nk2, ni1:ni2 + 1]
    xi_z = inputs.xi_z[nk2, ni1:ni2 + 1]
    zeta_x = inputs.zeta_x[nk2, ni1:ni2 + 1]
    zeta_z = inputs.zeta_z[nk2, ni1:ni2 + 1]
    e11, e12, e21, e22 = xi_x, xi_z, zeta_x, zeta_z
    if "lambda" in comps:
        lam = comps["lambda"][-1, :]
        mu = comps["mu"][-1, :]
        lam2mu = lam + _t(2.0) * mu
        A00 = lam2mu * e21 * e21 + mu * e22 * e22
        A01 = lam * e21 * e22 + mu * e22 * e21
        A10 = lam * e22 * e21 + mu * e21 * e22
        A11 = lam2mu * e22 * e22 + mu * e21 * e21
        B00 = -lam2mu * e21 * e11 - mu * e22 * e12
        B01 = -lam * e21 * e12 - mu * e22 * e11
        B10 = -lam * e22 * e11 - mu * e21 * e12
        B11 = -lam2mu * e22 * e12 - mu * e21 * e11
        sign = _t(1.0)
    elif "c15" in comps:
        c11 = comps["c11"][-1, :]
        c13 = comps["c13"][-1, :]
        c15 = comps["c15"][-1, :]
        c33 = comps["c33"][-1, :]
        c35 = comps["c35"][-1, :]
        c55 = comps["c55"][-1, :]
        A00 = (c11 * e21 + c15 * e22) * e21 + (
            c15 * e21 + c55 * e22
        ) * e22
        A10 = (c15 * e21 + c55 * e22) * e21 + (
            c13 * e21 + c35 * e22
        ) * e22
        A01 = (c15 * e21 + c13 * e22) * e21 + (
            c55 * e21 + c35 * e22
        ) * e22
        A11 = (c55 * e21 + c35 * e22) * e21 + (
            c35 * e21 + c33 * e22
        ) * e22
        B00 = (c11 * e11 + c15 * e12) * e21 + (
            c15 * e11 + c55 * e12
        ) * e22
        B10 = (c15 * e11 + c55 * e12) * e21 + (
            c13 * e11 + c35 * e12
        ) * e22
        B01 = (c15 * e11 + c13 * e12) * e21 + (
            c55 * e11 + c35 * e12
        ) * e22
        B11 = (c55 * e11 + c35 * e12) * e21 + (
            c35 * e11 + c33 * e12
        ) * e22
        sign = _t(-1.0)
    else:
        c11 = comps["c11"][-1, :]
        c13 = comps["c13"][-1, :]
        c33 = comps["c33"][-1, :]
        c55 = comps["c55"][-1, :]
        A00 = (c11 * e21) * e21 + (c55 * e22) * e22
        A10 = (c55 * e22) * e21 + (c13 * e21) * e22
        A01 = (c13 * e22) * e21 + (c55 * e21) * e22
        A11 = (c55 * e21) * e21 + (c33 * e22) * e22
        B00 = (c11 * e11) * e21 + (c55 * e12) * e22
        B10 = (c55 * e12) * e21 + (c13 * e11) * e22
        B01 = (c13 * e12) * e21 + (c55 * e11) * e22
        B11 = (c55 * e11) * e21 + (c33 * e12) * e22
        sign = _t(-1.0)

    A = [[A00, A01], [A10, A11]]
    B = [[B00, B01], [B10, B11]]
    for k in range(2):
        con = A[k][k]
        A[k][k] = torch.ones_like(con)
        for i in range(2):
            A[k][i] = A[k][i] / con
        for i in range(2):
            if i != k:
                con = A[i][k]
                A[i][k] = torch.zeros_like(con)
                for j in range(2):
                    A[i][j] = A[i][j] - A[k][j] * con
    AB = [[None, None], [None, None]]
    for i in range(2):
        for j in range(2):
            val = torch.zeros_like(A[0][0])
            for k in range(2):
                val = val + A[i][k] * B[k][j]
            AB[i][j] = sign * val

    vec = torch.zeros(nx * 4, dtype=torch.float32)
    mat = torch.stack(
        [AB[0][0], AB[0][1], AB[1][0], AB[1][1]], dim=1
    ).reshape(-1)
    vec[ni1 * 4:(ni2 + 1) * 4] = mat
    vecA = torch.zeros(nx * 4, dtype=torch.float32)
    # store_A is true only for viscoelastic GMB; not used by kernels, but
    # reproduce the stored inverted-A matrix for coefficient comparison.
    if "Qp" in comps:
        a_mat = torch.stack(
            [A[0][0], A[0][1], A[1][0], A[1][1]], dim=1
        ).reshape(-1)
        vecA[ni1 * 4:(ni2 + 1) * 4] = a_mat
    return vec.contiguous(), vecA.contiguous()


def prepare_boundary(boundary_params: Dict[str, Any], inputs, md, dt: float,
                     parallel=None):
    """Compute all boundary coefficient arrays for one Simulation."""
    dt = _f32(dt)
    sides = {}
    is_enable_free = 0
    is_enable_ablexp = 0
    for idim in range(2):
        for iside in range(2):
            pml, ablexp, free, num_layers, amax, bmax, ref_vel = _side(
                boundary_params, idim, iside
            )
            sides[(idim, iside)] = (
                pml, ablexp, free, num_layers, amax, bmax, ref_vel
            )
            if free == 1:
                is_enable_free = 1
            if ablexp == 1:
                is_enable_ablexp = 1

    xs = inputs.x.tolist()
    zs = inputs.z.tolist()
    ni1, ni2 = int(inputs.ni1), int(inputs.ni2)
    nk1, nk2 = int(inputs.nk1), int(inputs.nk2)
    nx, nz = int(inputs.nx), int(inputs.nz)

    use_mpi = parallel is not None and int(getattr(parallel, "size", 1)) > 1

    # CFSPML profiles and bounds.
    pml_bounds = [[None, None], [None, None]]
    for idim in range(2):
        for iside in range(2):
            num_layers = sides[(idim, iside)][3]
            p_ni1, p_ni2, p_nk1, p_nk2 = ni1, ni2, nk1, nk2
            if idim == 0 and iside == 0:
                p_ni2 = p_ni1 + num_layers
            if idim == 0 and iside == 1:
                p_ni1 = p_ni2 - num_layers
            if idim == 1 and iside == 0:
                p_nk2 = p_nk1 + num_layers
            if idim == 1 and iside == 1:
                p_nk1 = p_nk2 - num_layers
            pml_bounds[idim][iside] = (p_ni1, p_ni2, p_nk1, p_nk2)
    pml_geom = [[None, None], [None, None]]
    if use_mpi:
        # All ranks must enter the same collective reductions in the same
        # order, even for inactive sides.
        for idim in range(2):
            for iside in range(2):
                p_ni1, p_ni2, p_nk1, p_nk2 = pml_bounds[idim][iside]
                active = sides[(idim, iside)][0] == 1
                pml_geom[idim][iside] = _geom_len(
                    xs, zs, p_ni1, p_ni2, p_nk1, p_nk2, idim, active,
                    parallel,
                )
    pml_data = [[None, None], [None, None]]
    for idim in range(2):
        for iside in range(2):
            pml, ablexp, free, num_layers, amax, bmax, ref_vel = sides[
                (idim, iside)
            ]
            p_ni1, p_ni2, p_nk1, p_nk2 = pml_bounds[idim][iside]
            A = torch.zeros(0, dtype=torch.float32)
            B = torch.zeros(0, dtype=torch.float32)
            D = torch.zeros(0, dtype=torch.float32)
            if pml == 1:
                npoints = num_layers + 1
                if use_mpi:
                    L0, dh = pml_geom[idim][iside]
                else:
                    L0, dh = _geom_len(
                        xs, zs, p_ni1, p_ni2, p_nk1, p_nk2, idim, True,
                        parallel,
                    )
                num_lay = _f32(float(npoints - 1))
                Rpp = _pml_R(num_lay)
                dmax = _pml_dmax(L0, ref_vel, Rpp)
                a_list = [0.0] * npoints
                b_list = [0.0] * npoints
                d_list = [0.0] * npoints
                for n in range(npoints):
                    L = _fmul(float(n), dh)
                    idx = npoints - 1 - n if iside == 0 else n
                    d_list[idx] = _pml_d(L, L0, dmax)
                    a_list[idx] = _pml_a(L, L0, amax)
                    b_list[idx] = _pml_b(L, L0, bmax)
                    d_list[idx] = _fdiv(d_list[idx], b_list[idx])
                    a_list[idx] = _fadd(a_list[idx], d_list[idx])
                    b_list[idx] = _f32(1.0 / float(b_list[idx]))
                A = torch.tensor(a_list, dtype=torch.float32)
                B = torch.tensor(b_list, dtype=torch.float32)
                D = torch.tensor(d_list, dtype=torch.float32)
            pml_data[idim][iside] = {
                "is_pml": int(pml),
                "num_layers": int(num_layers),
                "ni1": int(p_ni1), "ni2": int(p_ni2),
                "nk1": int(p_nk1), "nk2": int(p_nk2),
                "A": A.contiguous(),
                "B": B.contiguous(),
                "D": D.contiguous(),
            }

    # ABLEXP blocks and mask profiles.
    ni = int(inputs.ni)
    nk = int(inputs.nk)
    blk = [None] * 4
    blk[0] = {
        "ni": int(sides[(0, 0)][3]),
        "ni1": ni1,
        "nk": nk,
        "nk1": nk1,
    }
    blk[0]["ni2"] = blk[0]["ni1"] + blk[0]["ni"] - 1
    blk[0]["nk2"] = blk[0]["nk1"] + blk[0]["nk"] - 1
    blk[1] = {
        "ni": int(sides[(0, 1)][3]),
        "nk": nk,
        "nk1": nk1,
    }
    blk[1]["ni1"] = ni2 - blk[1]["ni"] + 1
    blk[1]["ni2"] = blk[1]["ni1"] + blk[1]["ni"] - 1
    blk[1]["nk2"] = blk[1]["nk1"] + blk[1]["nk"] - 1
    ni_x = int(sides[(0, 0)][3]) + int(sides[(0, 1)][3])
    blk[2] = {
        "ni": ni - ni_x,
        "ni1": ni1 + int(sides[(0, 0)][3]),
        "nk": int(sides[(1, 0)][3]),
        "nk1": nk1,
    }
    blk[2]["ni2"] = blk[2]["ni1"] + blk[2]["ni"] - 1
    blk[2]["nk2"] = blk[2]["nk1"] + blk[2]["nk"] - 1
    blk[3] = {
        "ni": ni - ni_x,
        "ni1": ni1 + int(sides[(0, 0)][3]),
        "nk": int(sides[(1, 1)][3]),
    }
    blk[3]["ni2"] = blk[3]["ni1"] + blk[3]["ni"] - 1
    blk[3]["nk1"] = nk2 - blk[3]["nk"] + 1
    blk[3]["nk2"] = blk[3]["nk1"] + blk[3]["nk"] - 1
    for n in range(4):
        blk[n]["enable"] = 1 if (
            blk[n]["ni"] > 0 and blk[n]["nk"] > 0
        ) else 0

    abl_dh = [0.0, 0.0, 0.0, 0.0]
    if use_mpi:
        for n in range(4):
            idim = 0 if n < 2 else 1
            _, dh = _geom_len(
                xs, zs,
                blk[n]["ni1"], blk[n]["ni2"],
                blk[n]["nk1"], blk[n]["nk2"],
                idim, blk[n]["enable"] == 1, parallel,
            )
            abl_dh[n] = dh

    ex = torch.ones(nx, dtype=torch.float32)
    ez = torch.ones(nz, dtype=torch.float32)
    if is_enable_ablexp == 1:
        for n in range(4):
            if blk[n]["enable"] != 1:
                continue
            idim = 0 if n < 2 else 1
            if use_mpi:
                dh = abl_dh[n]
            else:
                _, dh = _geom_len(
                    xs, zs,
                    blk[n]["ni1"], blk[n]["ni2"],
                    blk[n]["nk1"], blk[n]["nk2"],
                    idim, True, None,
                )
            if n == 0:
                indices = [
                    blk[n]["ni"] - (i - blk[n]["ni1"])
                    for i in range(blk[n]["ni1"], blk[n]["ni2"] + 1)
                ]
                vals = _ablexp_masks(
                    indices, sides[(0, 0)][6], dt, blk[n]["ni"], dh
                )
                ex[blk[n]["ni1"]:blk[n]["ni2"] + 1] = vals
            elif n == 1:
                indices = [
                    i - blk[n]["ni1"] + 1
                    for i in range(blk[n]["ni1"], blk[n]["ni2"] + 1)
                ]
                vals = _ablexp_masks(
                    indices, sides[(0, 1)][6], dt, blk[n]["ni"], dh
                )
                ex[blk[n]["ni1"]:blk[n]["ni2"] + 1] = vals
            elif n == 2:
                indices = [
                    blk[n]["nk"] - (k - blk[n]["nk1"])
                    for k in range(blk[n]["nk1"], blk[n]["nk2"] + 1)
                ]
                vals = _ablexp_masks(
                    indices, sides[(1, 0)][6], dt, blk[n]["nk"], dh
                )
                ez[blk[n]["nk1"]:blk[n]["nk2"] + 1] = vals
            else:
                indices = [
                    k - blk[n]["nk1"] + 1
                    for k in range(blk[n]["nk1"], blk[n]["nk2"] + 1)
                ]
                vals = _ablexp_masks(
                    indices, sides[(1, 1)][6], dt, blk[n]["nk"], dh
                )
                ez[blk[n]["nk1"]:blk[n]["nk2"] + 1] = vals

    if is_enable_free == 1:
        if sides[(1, 1)][2] == 1:
            vec, vec_a = _free_surface_matrix(inputs, md, nx)
        else:
            vec = torch.zeros(nx * 4, dtype=torch.float32)
            vec_a = torch.zeros(nx * 4, dtype=torch.float32)
    else:
        vec = torch.zeros(0, dtype=torch.float32)
        vec_a = torch.zeros(0, dtype=torch.float32)

    return {
        "pml": pml_data,
        "blk": blk,
        "ablexp_Ex": ex.contiguous(),
        "ablexp_Ez": ez.contiguous(),
        "vecVx2Vz": vec.contiguous(),
        "vecA": vec_a.contiguous(),
    }
