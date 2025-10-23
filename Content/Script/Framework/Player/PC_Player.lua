--
-- DESCRIPTION
--
-- @COMPANY **
-- @AUTHOR **
-- @DATE ${date} ${time}
--

---@type PC_Player_C
local M = Class()
function M:ReceiveBeginPlay()
    self.StackUImanager = UE.UStackUImanager.GetStackUImanagerRef(self:GetWorld()) 
    --获取管理器来让ui入栈出栈 - 管理器只会然最顶层的UI显示;
    local BacUI =  self:CreateBackGround() --写在蓝图里面的函数用于快速创建最底层的背景UI;
    self.StackUImanager:ReSetBackground(BacUI) --设置最底层的背景UI，背景ui一直在，做特殊处理
    
    local Layer0 = self:CreateLayer0() --写在蓝图里面的函数用于快速创建第一层UI;
    self.StackUImanager:PushUI(Layer0) --入栈第一层UI
end


M["A_Released"] = function(self,key)
    print("A_Released")
end


-- function M:Initialize(Initializer)
-- end

-- function M:UserConstructionScript()
-- end

-- function M:ReceiveBeginPlay()
-- end

-- function M:ReceiveEndPlay()
-- end

-- function M:ReceiveTick(DeltaSeconds)
-- end

-- function M:ReceiveAnyDamage(Damage, DamageType, InstigatedBy, DamageCauser)
-- end

-- function M:ReceiveActorBeginOverlap(OtherActor)
-- end

-- function M:ReceiveActorEndOverlap(OtherActor)
-- end

return M
