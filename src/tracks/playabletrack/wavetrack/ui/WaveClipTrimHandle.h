/*!********************************************************************
*
 Audacity: A Digital Audio Editor

 WaveClipTrimHandle.h

 Vitaly Sverchinsky

 **********************************************************************/

#pragma once 

#include "UIHandle.h"
#include "WaveClip.h"

class WaveTrackView;
class WaveTrack;

class WaveClipTrimHandle : public UIHandle
{
    static constexpr int BoundaryThreshold = 5;

    enum class Border {
        Left,
        Right
    };

    std::pair<double, double> mRange;
    std::vector<std::shared_ptr<WaveClip>> mClips;

    int     mDragStartX{};
    Border  mTargetBorder{ Border::Left };
    double  mInitialBorderPosition{};

    static HitTestPreview HitPreview(const TenacityProject*, bool unsafe);

public:
    WaveClipTrimHandle(std::pair<double, double>  range, std::vector<std::shared_ptr<WaveClip>>  clips, Border targetBorder);

    static UIHandlePtr HitAnywhere(std::weak_ptr<WaveClipTrimHandle>& holder,
        WaveTrack* waveTrack,
        const TenacityProject* pProject,
        const TrackPanelMouseState& state);

    static UIHandlePtr HitTest(std::weak_ptr<WaveClipTrimHandle>& holder,
        WaveTrackView& view, const TenacityProject* pProject,
        const TrackPanelMouseState& state);

    HitTestPreview Preview(const TrackPanelMouseState& mouseState, TenacityProject* pProject) override;

    Result Click
    (const TrackPanelMouseEvent& event, TenacityProject* pProject) override;

    Result Drag
    (const TrackPanelMouseEvent& event, TenacityProject* pProject) override;

    Result Release
    (const TrackPanelMouseEvent& event, TenacityProject* pProject,
        wxWindow* pParent) override;

    Result Cancel(TenacityProject* pProject) override;
};
