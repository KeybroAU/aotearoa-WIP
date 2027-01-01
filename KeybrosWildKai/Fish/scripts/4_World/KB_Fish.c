// Whole fish behave like the game's mackerel: too big to cook whole, and they go off.
class KB_Fish_Base extends Mackerel {}
class KB_Snapper extends KB_Fish_Base {}
class KB_BlueCod extends KB_Fish_Base {}
class KB_Hoki extends KB_Fish_Base {}
class KB_Kahawai extends KB_Fish_Base {}
class KB_Kingfish extends KB_Fish_Base {}
class KB_Tarakihi extends KB_Fish_Base {}
class KB_RedGurnard extends KB_Fish_Base {}
class KB_BrownTrout extends KB_Fish_Base {}
class KB_RainbowTrout extends KB_Fish_Base {}
class KB_LongfinEel extends KB_Fish_Base {}

// Fillets cook, dry, burn and rot like the mackerel's. Being mackerel fillets also lets them go in the
// Kiwi QOL billy for fish and chips.
class KB_FishFillet_Base extends MackerelFilletMeat {}
class KB_SnapperFillet extends KB_FishFillet_Base {}
class KB_BlueCodFillet extends KB_FishFillet_Base {}
class KB_HokiFillet extends KB_FishFillet_Base {}
class KB_KahawaiFillet extends KB_FishFillet_Base {}
class KB_KingfishFillet extends KB_FishFillet_Base {}
class KB_TarakihiFillet extends KB_FishFillet_Base {}
class KB_RedGurnardFillet extends KB_FishFillet_Base {}
class KB_BrownTroutFillet extends KB_FishFillet_Base {}
class KB_RainbowTroutFillet extends KB_FishFillet_Base {}
class KB_LongfinEelFillet extends KB_FishFillet_Base {}
