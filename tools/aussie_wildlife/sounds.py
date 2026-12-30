"""Make the animal sounds from scratch: a buzzing throat pushed through a few resonances, plus breath.

    pip install numpy scipy soundfile
    python sounds.py
"""
import pathlib

import numpy as np
import soundfile
from scipy.ndimage import gaussian_filter1d
from scipy.signal import butter, sosfilt

RATE = 44100
OUT = pathlib.Path(__file__).resolve().parents[2] / "KeybrosAussieWildlife" / "sounds"
rng = np.random.default_rng(7)


def curve(seconds, points):
    t = np.linspace(0, 1, int(seconds * RATE))
    x, y = zip(*points)
    return gaussian_filter1d(np.interp(t, x, y), RATE * .012, mode="nearest")


def wobble(n, rate, depth):
    x = gaussian_filter1d(rng.normal(size=n), RATE / rate / 4, mode="wrap")
    return 1 + depth * x / x.std()


def throat(pitch, rough=.02, sharp=1.0):
    """Glottal pulses. rough makes every cycle a little different, which is what reads as a growl."""
    f = pitch * wobble(len(pitch), 9, .015) * wobble(len(pitch), 60, rough)
    phase = np.cumsum(f) / RATE
    k = np.floor(phase).astype(int)
    level = 1 + rng.normal(0, rough * 6, k.max() + 2)
    x = phase % 1
    pulse = np.where(x < .6, .5 - .5 * np.cos(np.pi * x / .6 * 2), 0) ** sharp - .25
    return pulse * level[k]


def breath(n, lo, hi):
    return sosfilt(butter(2, (lo, hi), "band", fs=RATE, output="sos"), rng.normal(size=n)) * 2


def mouth(x, *resonances):
    """Resonances are (frequency, width, gain)."""
    out = np.zeros_like(x)
    for f, w, g in resonances:
        out += g * sosfilt(butter(2, (max(f - w / 2, 25), f + w / 2), "band", fs=RATE, output="sos"), x)
    return out


def drive(x, k):
    x = x / np.abs(x).max()
    return np.tanh(x * k)


def room(x, tail, wet):
    """A short outdoor tail so far calls sit in the bush."""
    n = int(tail * RATE)
    ir = rng.normal(size=n) * np.exp(-np.linspace(0, 7, n))
    ir = sosfilt(butter(1, (150, 2500), "band", fs=RATE, output="sos"), ir)
    ir /= np.sqrt((ir ** 2).sum())
    size = len(x) + n
    y = np.fft.irfft(np.fft.rfft(x, size) * np.fft.rfft(ir, size), size)
    return np.pad(x, (0, n)) + wet * y * np.abs(x).max() / np.abs(y).max()


def save(name, x, peak=.89):
    x = sosfilt(butter(2, 28, "high", fs=RATE, output="sos"), x)
    fade = int(.008 * RATE)
    x[:fade] *= np.linspace(0, 1, fade)
    x[-fade * 6:] *= np.linspace(1, 0, fade * 6)
    x = x / np.abs(x).max() * peak
    OUT.mkdir(parents=True, exist_ok=True)
    with soundfile.SoundFile(OUT / f"{name}.ogg", "w", RATE, 1, format="OGG", subtype="VORBIS") as f:
        for i in range(0, len(x), RATE):
            f.write(x[i:i + RATE])


def koala_bellow():
    """Snore in, belch out, over and over. The real thing sounds far too big for the animal."""
    bits = []
    for i in range(6):
        s = .75 - .05 * i
        n = int(s * RATE)
        snore = mouth(breath(n, 120, 1800) * (.5 + throat(curve(s, [(0, 34), (1, 46)]), .06)), (420, 260, 1), (1250, 500, .7))
        bits += [snore * curve(s, [(0, 0), (.3, .5), (.8, .6), (1, 0)]) * .55]
        s = .62 - .03 * i
        out = mouth(throat(curve(s, [(0, 62), (.3, 48), (1, 30)]), .05, 2), (110, 90, 1.4), (330, 160, 1), (820, 300, .5), (2100, 700, .15))
        bits += [drive(out, 2.2) * curve(s, [(0, 0), (.08, 1), (.6, .8), (1, 0)]) * (1 - .1 * i)]
    return room(np.concatenate(bits), .5, .25)


def squeal(start, top, end, s, rough):
    p = curve(s, [(0, start), (.25, top), (.6, top * .85), (1, end)])
    x = mouth(throat(p, rough, 3), (900, 500, .8), (1900, 700, 1), (3300, 1200, .7)) + mouth(breath(len(p), 800, 6000), (2600, 2400, .12))
    return drive(x, 2.5) * curve(s, [(0, 0), (.06, 1), (.7, .8), (1, 0)])


def growl(s, low, high):
    p = curve(s, [(0, low), (.4, high), (1, low * .9)])
    x = mouth(throat(p, .10, 2.5), (160, 140, 1.2), (520, 260, 1), (1150, 450, .8), (2600, 900, .35))
    x += mouth(breath(len(p), 300, 5000) * (.4 + .6 * np.abs(throat(p, .1))), (1400, 1200, .3))
    return drive(x, 4) * curve(s, [(0, 0), (.12, .8), (.5, 1), (.85, .7), (1, 0)])


def shriek():
    a = squeal(500, 1150, 700, 1.0, .05)
    g = growl(1.0, 70, 120)
    return room(a * .9 + g * .6, .6, .3)


def roar(s, low, high):
    p = curve(s, [(0, low * 1.1), (.2, high), (.6, high * .85), (1, low * .7)])
    x = mouth(throat(p, .09, 2.2), (120, 110, 1.6), (430, 240, 1.2), (900, 380, .9), (2300, 900, .35))
    x += .6 * mouth(throat(p * .503, .12, 2), (90, 80, 1.3), (380, 200, .8))
    x += mouth(breath(len(p), 200, 5000), (1100, 1000, .35))
    return room(drive(x, 4.5) * curve(s, [(0, 0), (.1, .75), (.3, 1), (.7, .8), (1, 0)]), 1.2, .35)


def whoop(points, s):
    p = curve(s, points)
    x = mouth(throat(p, .012, 1.4), (300, 200, 1), (560, 260, 1), (1100, 400, .25)) + mouth(breath(len(p), 200, 2500), (500, 500, .10))
    return drive(x, 1.3) * curve(s, [(0, 0), (.15, .6), (.6, 1), (.9, .7), (1, 0)])


if __name__ == "__main__":
    quiet = lambda s: np.zeros(int(s * RATE))
    save("koala_bellow", koala_bellow())
    save("koala_squeal", room(np.concatenate([squeal(420, 760, 520, .45, .06), quiet(.08), squeal(400, 690, 430, .6, .07)]), .3, .15))
    save("dropbear_shriek", shriek())
    save("dropbear_growl1", room(growl(1.7, 52, 78), .25, .12))
    save("dropbear_growl2", room(np.concatenate([growl(.7, 60, 95), quiet(.06), growl(1.0, 55, 110)]), .25, .12))
    save("yowie_whoop1", room(whoop([(0, 150), (.5, 210), (.85, 430), (1, 400)], 1.5), 2.6, .7))
    save("yowie_whoop2", room(np.concatenate([whoop([(0, 170), (.7, 380), (1, 360)], .8), quiet(.5), whoop([(0, 160), (.7, 400), (1, 340)], .95), quiet(.55), whoop([(0, 150), (.6, 330), (1, 180)], 1.3)]), 2.6, .7))
    save("yowie_roar1", roar(2.4, 68, 105))
    save("yowie_roar2", roar(3.0, 60, 125))
    save("yowie_grunt", room(np.concatenate([growl(.38, 58, 82), quiet(.05), growl(.5, 50, 66)]), .3, .15))
