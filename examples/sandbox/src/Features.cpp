#include "Feature.h"

#include <core/Assert.h>

#ifdef TEMPLATE_HAS_SOCKETS
#include "LoopbackDemo.h"
#endif
#ifdef TEMPLATE_HAS_RELAY
#include "OnlineDemo.h"
#endif
#ifdef TEMPLATE_HAS_GPU_COMPUTE
#include "BallDemo.h"
#endif

std::vector<std::unique_ptr<Feature>> makeFeatures([[maybe_unused]] const FeatureHost& host)
{
    CORE_ASSERT(host.resetScene != nullptr);
    CORE_ASSERT(!host.title.empty());
    std::vector<std::unique_ptr<Feature>> features;
#ifdef TEMPLATE_HAS_SOCKETS
    features.push_back(std::make_unique<LoopbackDemo>(host));
#endif
#ifdef TEMPLATE_HAS_RELAY
    features.push_back(std::make_unique<OnlineDemo>(host));
#endif
#ifdef TEMPLATE_HAS_GPU_COMPUTE
    features.push_back(std::make_unique<BallDemo>());
#endif
    return features;
}
