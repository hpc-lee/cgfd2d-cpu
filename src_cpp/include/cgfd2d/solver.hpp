#pragma once

#include "cgfd2d/simulation.hpp"

namespace cgfd2d {

SimResult run_simulation(Grid& gd, Medium& md, Source& src,
                         const SimulationParams& params,
                         const FdScheme& fd);

} // namespace cgfd2d
