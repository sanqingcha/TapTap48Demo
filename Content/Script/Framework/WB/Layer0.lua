--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WB_Layer0_C
local M = Class()

function M:Construct()
    self:BindHoveredAnim(self.Button_Start    ,self.Anim_Hovered_Start     )
    self:BindHoveredAnim(self.Button_Setting  ,self.Anim_Hovered_Setting   )
    self:BindHoveredAnim(self.Button_Developer,self.Anim_Hovered_Developer )
    self:BindHoveredAnim(self.Button_Exit     ,self.Anim_Hovered_Exit      )
end

function M:BindHoveredAnim(Button,Anim)
    Button.OnHovered:Add(self,function()
        self:PlayAnimation(Anim,0,1,UE.EUMGSequencePlayMode.Forward,1)
    end)
    Button.OnUnhovered:Add(self,function()
        self:PlayAnimation(Anim,0,1,UE.EUMGSequencePlayMode.Reverse,1)
    end)
end

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end

-- function M:Construct()
-- end

--function M:Tick(MyGeometry, InDeltaTime)
--end

return M
