// KeybrosKiwiQOL -- Keybrobi 18V LED Site Worklight Floodlight Beam
// Crisp 5600K cool-white wide-angle LED SpotLightBase with zero flare flicker for night base building.

class Keybro_SiteWorklightLight extends SpotLightBase
{
	protected static float m_DefaultBrightness = 6.2;
	protected static float m_DefaultRadius = 32.0;

	void Keybro_SiteWorklightLight()
	{
		SetVisibleDuringDaylight(true);
		SetRadiusTo(m_DefaultRadius);
		SetSpotLightAngle(140.0);
		SetCastShadow(true);
		SetBrightnessTo(m_DefaultBrightness);
		SetFadeOutTime(0.25);
		SetAmbientColor(0.86, 0.94, 1.0);
		SetDiffuseColor(0.90, 0.96, 1.0);
		SetFlickerAmplitude(0.0);
		SetFlickerSpeed(0.0);
		SetFlareVisible(false);
	}
};
