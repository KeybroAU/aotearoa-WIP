"""Small Blender helpers: put meshes in an empty scene and photograph them. Needs: pip install bpy numpy scipy pillow"""
import os
import tempfile

import bpy
import numpy as np
from mathutils import Matrix, Vector
from PIL import Image
from scipy import ndimage

SCENE = bpy.context.scene
for o in list(bpy.data.objects):
    bpy.data.objects.remove(o)
SCENE.render.engine = "CYCLES"
SCENE.cycles.device = "CPU"
SCENE.cycles.transparent_max_bounces = 40
SCENE.render.film_transparent = True
SCENE.render.image_settings.file_format = "PNG"
SCENE.render.image_settings.color_mode = "RGBA"
SCENE.render.image_settings.color_depth = "16"
SCENE.view_settings.view_transform = "Raw"


def clear():
    for o in list(bpy.data.objects):
        bpy.data.objects.remove(o)
    for group in (bpy.data.meshes, bpy.data.materials, bpy.data.cameras, bpy.data.lights):
        for x in list(group):
            group.remove(x)


def image(name, pixels, colour="sRGB"):
    """An RGB or RGBA array (row 0 at the top) as a Blender image."""
    a = np.asarray(pixels)
    if a.dtype == np.uint8:
        a = a / 255
    if a.shape[2] == 3:
        a = np.dstack([a, np.ones(a.shape[:2])])
    img = bpy.data.images.new(name, a.shape[1], a.shape[0], alpha=True)
    img.colorspace_settings.name = "Non-Color"     # everything stays in the numbers we paint with
    img.alpha_mode = "CHANNEL_PACKED"
    img.pixels.foreach_set(a[::-1].astype(np.float32).ravel())
    img.pack()
    return img


def join(parts):
    """[(points, faces, uv, tone)] to one."""
    vs, fs, us, ts, n = [], [], [], [], 0
    for v, f, uv, tone in parts:
        vs.append(v), us.append(uv), ts.append(tone)
        fs += [[int(i) + n for i in q] for q in f]
        n += len(v)
    return np.vstack(vs), fs, np.vstack(us), np.concatenate(ts)


def tube(points, radii, sides=8, tile=.5, cap=False):
    points, radii = np.asarray(points, float), np.asarray(radii, float)
    d = np.gradient(points, axis=0)
    d /= np.maximum(np.linalg.norm(d, axis=1, keepdims=True), 1e-9)
    ref = np.array((0, 0, 1.)) if abs(d[0][2]) < .8 else np.array((1., 0, 0))
    v, uv, along = [], [], 0
    around = max(1, round(2 * np.pi * radii.max() / tile * 2))
    for i, (p, t, r) in enumerate(zip(points, d, radii)):
        a = ref - t * (ref @ t)
        a /= np.linalg.norm(a)
        ref = a
        b = np.cross(t, a)
        if i:
            along += np.linalg.norm(points[i] - points[i - 1])
        for k in range(sides + 1):
            w = 2 * np.pi * k / sides
            v.append(p + (a * np.cos(w) + b * np.sin(w)) * r)
            uv.append((k / sides * around, along / tile))
    s = sides + 1
    f = [(i * s + k, i * s + k + 1, (i + 1) * s + k + 1, (i + 1) * s + k) for i in range(len(points) - 1) for k in range(sides)]
    return np.array(v), f, np.array(uv)


def material(image=None, colour=(200, 200, 200), mode="colour", cutout=False, lit=False, normal=None, gloss=.3):
    m = bpy.data.materials.new("m")
    m.use_nodes = True
    t = m.node_tree
    t.nodes.clear()
    new, link = t.nodes.new, t.links.new
    out = new("ShaderNodeOutputMaterial")
    alpha = None
    if image:
        tex = new("ShaderNodeTexImage")
        tex.image = image
        base, alpha = tex.outputs["Color"], tex.outputs["Alpha"]
    else:
        rgb = new("ShaderNodeRGB")
        rgb.outputs[0].default_value = (*(c / 255 for c in colour), 1)
        base = rgb.outputs[0]

    def maths(op, a, b):
        n = new("ShaderNodeVectorMath")
        n.operation = op
        for i, x in enumerate((a, b)):
            if hasattr(x, "links"):
                link(x, n.inputs[i])
            elif op == "SCALE" and i:
                n.inputs["Scale"].default_value = x
            else:
                n.inputs[i].default_value = x
        return n.outputs[0]

    tone = new("ShaderNodeAttribute")
    tone.attribute_name = "tone"
    base = maths("MULTIPLY", base, tone.outputs["Color"])
    if lit:
        g = new("ShaderNodeGamma")
        g.inputs[1].default_value = 2.2
        link(base, g.inputs[0])
        sh = new("ShaderNodeBsdfPrincipled")
        link(g.outputs[0], sh.inputs["Base Color"])
        sh.inputs["Roughness"].default_value = 1 - gloss
        sh.inputs["Specular IOR Level"].default_value = .25
        if normal:
            nt = new("ShaderNodeTexImage")
            nt.image = normal
            nm = new("ShaderNodeNormalMap")
            link(nt.outputs[0], nm.inputs["Color"])
            link(nm.outputs[0], sh.inputs["Normal"])
        shader = sh.outputs[0]
        if cutout:
            tr = new("ShaderNodeBsdfTranslucent")
            link(g.outputs[0], tr.inputs[0])
            mix = new("ShaderNodeMixShader")
            mix.inputs[0].default_value = .28
            link(shader, mix.inputs[1]), link(tr.outputs[0], mix.inputs[2])
            shader = mix.outputs[0]
    else:
        em = new("ShaderNodeEmission")
        if mode == "normal":
            geo = new("ShaderNodeNewGeometry")
            to = new("ShaderNodeVectorTransform")
            to.vector_type, to.convert_from, to.convert_to = "NORMAL", "WORLD", "CAMERA"
            link(geo.outputs["Normal"], to.inputs[0])
            half = maths("MULTIPLY", to.outputs[0], (.5, .5, -.5))
            link(maths("ADD", half, (.5, .5, .5)), em.inputs[0])
        else:
            ao = new("ShaderNodeAmbientOcclusion")
            ao.samples = 8
            ao.inputs["Distance"].default_value = .25 if cutout else .03
            ramp = new("ShaderNodeMapRange")
            link(ao.outputs["AO"], ramp.inputs[0])
            ramp.inputs["To Min"].default_value = .8 if mode == "far" else .62
            scale = new("ShaderNodeVectorMath")
            scale.operation = "SCALE"
            link(base, scale.inputs[0]), link(ramp.outputs[0], scale.inputs["Scale"])
            link(scale.outputs[0], em.inputs[0])
        shader = em.outputs[0]
    if cutout and alpha:
        clear_ = new("ShaderNodeBsdfTransparent")
        cut = new("ShaderNodeMath")
        cut.operation = "GREATER_THAN"
        cut.inputs[1].default_value = .4
        link(alpha, cut.inputs[0])
        mix = new("ShaderNodeMixShader")
        link(cut.outputs[0], mix.inputs[0]), link(clear_.outputs[0], mix.inputs[1]), link(shader, mix.inputs[2])
        shader = mix.outputs[0]
    link(shader, out.inputs[0])
    return m


def mesh(v, f, uv=None, tone=None, normals=None, name="mesh", at=None, **look):
    """y-up points (as DayZ has them) into Blender's z-up scene. uv is per point, v counted upwards."""
    v = np.asarray(v, float)
    me = bpy.data.meshes.new(name)
    me.from_pydata(np.stack([v[:, 0], -v[:, 2], v[:, 1]], 1).tolist(), [], [list(map(int, q)) for q in f])
    loops = np.empty(len(me.loops), np.int32)
    me.loops.foreach_get("vertex_index", loops)
    if uv is not None:
        me.uv_layers.new().data.foreach_set("uv", np.asarray(uv, np.float32)[loops].ravel())
    c = np.ones((len(v), 4), np.float32)
    if tone is not None:
        c[:, :3] = np.asarray(tone)[:, None]
    me.color_attributes.new("tone", "FLOAT_COLOR", "POINT").data.foreach_set("color", c.ravel())
    me.polygons.foreach_set("use_smooth", np.ones(len(me.polygons), bool))
    if normals is not None:
        n = np.asarray(normals, float)
        me.normals_split_custom_set_from_vertices(np.stack([n[:, 0], -n[:, 2], n[:, 1]], 1).tolist())
    o = bpy.data.objects.new(name, me)
    o["look"] = 1
    LOOKS[me.name] = look
    SCENE.collection.objects.link(o)
    if at is not None:
        o.matrix_world = at
    return o


LOOKS = {}


def _shoot(size, samples):
    path = os.path.join(tempfile.gettempdir(), f"shot{os.getpid()}.png")
    SCENE.render.resolution_x, SCENE.render.resolution_y = size
    SCENE.render.resolution_percentage = 100
    SCENE.cycles.samples = samples
    SCENE.render.filepath = path
    bpy.ops.render.render(write_still=True)
    img = bpy.data.images.load(path)
    img.colorspace_settings.name = "Non-Color"
    a = np.empty(size[0] * size[1] * 4, np.float32)
    img.pixels.foreach_get(a)
    bpy.data.images.remove(img)
    return a.reshape(size[1], size[0], 4)[::-1].copy()


def camera(eye, to, ortho=None, fov=45, up=(0, 1, 0)):
    eye, to = (Vector((p[0], -p[2], p[1])) for p in (eye, to))
    up = Vector((up[0], -up[2], up[1]))
    cam = bpy.data.cameras.new("cam")
    o = bpy.data.objects.new("cam", cam)
    back = (eye - to).normalized()
    right = up.cross(back).normalized()
    top = back.cross(right)
    o.matrix_world = Matrix.Translation(eye) @ Matrix((right, top, back)).transposed().to_4x4()
    if ortho:
        cam.type, cam.ortho_scale = "ORTHO", ortho
    else:
        cam.angle = np.radians(fov)
    SCENE.collection.objects.link(o)
    SCENE.camera = o
    return o


def flat(centre, towards, size, pixels, mode, up=(0, 1, 0)):
    """An unlit picture, straight on, of a square `size` metres wide. mode: colour or normal."""
    for o in bpy.data.objects:
        if o.type == "MESH":
            o.data.materials.clear()
            o.data.materials.append(material(mode=mode, **LOOKS[o.data.name]))
    c = np.array(centre, float)
    cam = camera(c + np.array(towards, float) * 20, c, ortho=size, up=up)
    shot = _shoot((pixels, pixels), 24)
    bpy.data.objects.remove(cam)
    return shot


def photo(eye, to, size, samples=96, fov=45, sun=(48, 28), exposure=0.0):
    """A lit picture, as the plant would look outdoors."""
    for o in bpy.data.objects:
        if o.type == "MESH" and not o.data.materials:
            o.data.materials.append(material(lit=True, **LOOKS[o.data.name]))
    world = bpy.data.worlds.new("sky")
    world.use_nodes = True
    bg = next(n for n in world.node_tree.nodes if n.type == "BACKGROUND")
    bg.inputs[0].default_value = (.52, .67, .92, 1)
    bg.inputs[1].default_value = .85
    SCENE.world = world
    light = bpy.data.lights.new("sun", "SUN")
    light.energy, light.angle, light.color = 3.6, .02, (1, .94, .84)
    o = bpy.data.objects.new("sun", light)
    o.rotation_euler = (np.radians(sun[0]), 0, np.radians(sun[1]))
    SCENE.collection.objects.link(o)
    SCENE.render.film_transparent = False
    SCENE.cycles.use_denoising = True
    SCENE.view_settings.view_transform = "AgX"
    SCENE.view_settings.exposure = exposure
    camera(eye, to, fov=fov)
    shot = _shoot(size, samples)
    SCENE.render.film_transparent = True
    SCENE.cycles.use_denoising = False
    SCENE.view_settings.view_transform = "Raw"
    return shot


def fill(rgb, solid):
    """Spread colours into the empty parts, so cut-out edges don't go pale when seen from afar."""
    _, (i, j) = ndimage.distance_transform_edt(~solid, return_indices=True)
    return rgb[i, j]


def save_cutout(a, path):
    alpha = a[..., 3]
    rgb = a[..., :3] / np.maximum(alpha, 1e-3)[..., None]
    rgb = fill(rgb, alpha > .5)
    alpha = np.clip((alpha - .5) * 1.6 + .55, 0, 1) * (alpha > .1)
    Image.fromarray(np.uint8(np.clip(np.dstack([rgb, alpha]), 0, 1) * 255)).save(path, optimize=True)


def save_normal(a, alpha, path):
    """Camera-space normals to the green-down map DayZ reads."""
    n = a[..., :3] / np.maximum(a[..., 3:], 1e-3) * 2 - 1
    solid = alpha > .5
    n[~solid] = (0, 0, 1)
    n[..., 1] *= -1
    n[..., 2] = np.maximum(n[..., 2], .35)
    n /= np.linalg.norm(n, axis=-1, keepdims=True)
    Image.fromarray(np.uint8((n * .5 + .5) * 255)).save(path, optimize=True)
