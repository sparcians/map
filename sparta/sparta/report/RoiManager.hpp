// <RoiManager> -*- C++ -*-

#pragma once

#include "sparta/kernel/Scheduler.hpp"
#include "sparta/simulation/RootTreeNode.hpp"
#include "sparta/trigger/ExpressionTrigger.hpp"

#include <cstdint>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace sparta {

class RoiManager
{
public:
    explicit RoiManager(RootTreeNode* root) : root_(root) {
    }

    ~RoiManager() {
        if (registered_) {
            root_->DEREGISTER_FOR_NOTIFICATION(handleROI_, uint64_t, "roi_region");
        }
    }

    void onFinalizeFramework() {
        if (!roi_triggers_.empty()) {
            root_->REGISTER_FOR_NOTIFICATION(handleROI_, uint64_t, "roi_region");
            registered_ = true;
        }
    }

    void addRoiTrigger(uint64_t roi, trigger::ExpressionTrigger* trigger) {
        sparta_assert(!registered_);
        sparta_assert(roi > 0);
        auto& triggers = roi_triggers_[roi];
        if (std::find(triggers.begin(), triggers.end(), trigger) == triggers.end()) {
            triggers.push_back(trigger);
        }

        // ROI triggers are always suspended until postNotification()
        // is called to activate their ROI.
        trigger->suspend();
    }

private:
    void handleROI_(const uint64_t& active_roi) {
        // Reports not tied to this ROI are suspended below, so an ROI with
        // no reports means nothing will be collected for it. Warn once per ROI.
        if (roi_triggers_.count(active_roi) == 0 &&
            warned_rois_.insert(active_roi).second) {
            std::cerr << "Warning: ROI " << active_roi << " was activated at tick ";
            if (auto scheduler = root_->getScheduler()) {
                std::cerr << scheduler->getCurrentTick();
            } else {
                std::cerr << "<unknown>";
            }
            std::cerr << " but no reports are defined for it; all ROI reports "
                      << "are suspended until a defined ROI is activated" << std::endl;
        }

        for (auto& [roi, triggers] : roi_triggers_) {
            if (roi == active_roi) {
                for (auto trig : triggers) {
                    trig->awaken();
                }
            } else {
                for (auto trig : triggers) {
                    trig->suspend();
                }
            }
        }
    }

    RootTreeNode* root_ = nullptr;
    bool registered_ = false;
    std::unordered_set<uint64_t> warned_rois_;
    std::unordered_map<uint64_t, std::vector<trigger::ExpressionTrigger*>> roi_triggers_;
};

} // namespace sparta
