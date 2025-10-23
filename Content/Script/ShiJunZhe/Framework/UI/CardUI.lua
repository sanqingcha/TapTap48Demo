--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type WB_Card_C
local M = Class()

function M:Construct()
    self.Selecting = false
    self.Following = false
    self.PressedIsVaild = false
    self.ReleasedIsVaild = false
    self.CardButton.OnHovered:Add(self,self.OnMouseHovered)
    self.CardButton.OnUnhovered:Add(self,self.OnMouseUnhovered)

    self.CardButton.OnPressed:Add(self,self.OnMousePressed)
    self.CardButton.OnReleased:Add(self,self.OnMouseReleased)
end
--封装动画播放函数减少代码量
function M:PlayAnimForward(Anim)
    self:PlayAnimation(self.AnimHovered,0,1,UE.EUMGSequencePlayMode.Forward,1)
end--正向播放
function M:PlayAnimForward(Anim)
    self:PlayAnimation(self.AnimHovered,0,1,UE.EUMGSequencePlayMode.Reverse,1)
end--反向播放


--- 鼠标悬浮在卡牌上效果函数
function M:OnMouseHovered()
    if self.Following then return end
    if self.Selecting then self:PlayAnimationForward(self.PressedHovered)
    else   self:PlayAnimationForward(self.AnimHovered) end
    self:Sound_Hovered()
end

function M:OnMouseUnhovered()
    if self.Following then return end
    if self.Selecting then 
        self:PlayAnimationReverse(self.PressedHovered)  
    else   
        self:PlayAnimationReverse(self.AnimHovered) 
    end
end

function M:OnPressedDelayFunc()
    if self.ReleasedIsVaild then return end
    UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):PressedCard(self.mHash)
    self.PressedIsVaild = true
    self.Following = true
end
function M:OnMousePressed()
    self.ReleasedIsVaild = false
    self.PressedIsVaild = false
    self.TimerHandle = UE.UKismetSystemLibrary.K2_SetTimer(self, "OnPressedDelayFunc", 0.15, false)
end



function M:OnMouseReleased()
    self.Following = false
    self.ReleasedIsVaild = true
    if self.PressedIsVaild then
         UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):ReleasedCard(self.mHash)
    else
        if self.Selecting then
            self:PlayAnimationReverse(self.AnimPressed)
            --拖拽
            UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):RemoveSelectingCard(self.mHash)
        else
            if UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):isPlayerTurnNow() then
                if UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):CurrCardCanSelected(self.mHash,self.CardData) then 
                    self:PlayAnimationForward(self.AnimPressed)
                    UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):AddSelectingCard(self.mHash,self.CardData)
                else
                    self:PlayAnimationReverse(self.AnimPressed_FR) return
                end
                --//
                -- if self.CardData.CardType == UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):GetBossData().CardType then
                --     self.CantImage:SetVisibility(UE.ESlateVisibility.HitTestInvisible)
                -- else
                --     self.CantImage:SetVisibility(UE.ESlateVisibility.Hidden)
                -- end
            else
                self:PlayAnimationForward(self.AnimPressed)
                UE.UFunctionReflectionTool.GetSJZGameManager(self:GetWorld()):AddSelectingCard(self.mHash,self.CardData)
            end
        end
        self:Sound_Select()
        self.Selecting = not self.Selecting
    end
end

--function M:Initialize(Initializer)
--end

--function M:PreConstruct(IsDesignTime)
--end



--function M:Tick(MyGeometry, InDeltaTime)
--end

return M
