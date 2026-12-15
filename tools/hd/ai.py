"""The AI that makes the pictures finer: Real-ESRGAN, 4 times as large, on the computer's processor (torch).
'anime' (RealESRGAN_x4plus_anime_6B) keeps drawn pictures crisp: menus, words, riders. 'photo' (RealESRGAN_x4plus)
keeps natural ones natural: snow and rock of the courses. The models are downloaded once into build/hd/models."""
import os
import urllib.request
import numpy as np
from PIL import Image

MODELS = {
    'anime': ('RealESRGAN_x4plus_anime_6B.pth', 6,
              'https://github.com/xinntao/Real-ESRGAN/releases/download/v0.2.2.4/RealESRGAN_x4plus_anime_6B.pth'),
    'photo': ('RealESRGAN_x4plus.pth', 23,
              'https://github.com/xinntao/Real-ESRGAN/releases/download/v0.1.0/RealESRGAN_x4plus.pth'),
}
FOLDER = 'build/hd/models'
_nets = {}


def _network(blocks):
    import torch
    from torch import nn
    from torch.nn import functional as F

    class RDB(nn.Module):
        def __init__(s, f=64, g=32):
            super().__init__()
            s.conv1 = nn.Conv2d(f, g, 3, 1, 1); s.conv2 = nn.Conv2d(f + g, g, 3, 1, 1)
            s.conv3 = nn.Conv2d(f + 2 * g, g, 3, 1, 1); s.conv4 = nn.Conv2d(f + 3 * g, g, 3, 1, 1)
            s.conv5 = nn.Conv2d(f + 4 * g, f, 3, 1, 1); s.l = nn.LeakyReLU(0.2, True)

        def forward(s, x):
            x1 = s.l(s.conv1(x)); x2 = s.l(s.conv2(torch.cat((x, x1), 1)))
            x3 = s.l(s.conv3(torch.cat((x, x1, x2), 1))); x4 = s.l(s.conv4(torch.cat((x, x1, x2, x3), 1)))
            return s.conv5(torch.cat((x, x1, x2, x3, x4), 1)) * 0.2 + x

    class RRDB(nn.Module):
        def __init__(s, f=64, g=32):
            super().__init__()
            s.rdb1 = RDB(f, g); s.rdb2 = RDB(f, g); s.rdb3 = RDB(f, g)

        def forward(s, x):
            return s.rdb3(s.rdb2(s.rdb1(x))) * 0.2 + x

    class RRDBNet(nn.Module):
        def __init__(s, nb, f=64, g=32):
            super().__init__()
            s.conv_first = nn.Conv2d(3, f, 3, 1, 1); s.body = nn.Sequential(*[RRDB(f, g) for _ in range(nb)])
            s.conv_body = nn.Conv2d(f, f, 3, 1, 1); s.conv_up1 = nn.Conv2d(f, f, 3, 1, 1)
            s.conv_up2 = nn.Conv2d(f, f, 3, 1, 1); s.conv_hr = nn.Conv2d(f, f, 3, 1, 1)
            s.conv_last = nn.Conv2d(f, 3, 3, 1, 1); s.l = nn.LeakyReLU(0.2, True)

        def forward(s, x):
            feat = s.conv_first(x); feat = feat + s.conv_body(s.body(feat))
            feat = s.l(s.conv_up1(F.interpolate(feat, scale_factor=2, mode='nearest')))
            feat = s.l(s.conv_up2(F.interpolate(feat, scale_factor=2, mode='nearest')))
            return s.conv_last(s.l(s.conv_hr(feat)))

    return RRDBNet(blocks)


def model_file(kind):
    name, _, url = MODELS[kind]
    path = os.path.join(FOLDER, name)
    if not os.path.exists(path):
        os.makedirs(FOLDER, exist_ok=True)
        print('downloading', url)
        urllib.request.urlretrieve(url, path + '.part')
        os.replace(path + '.part', path)
    return path


def esrgan(img, kind):
    """4 times as large: the colours only (RGB)"""
    import torch
    net = _nets.get(kind)
    if net is None:
        net = _network(MODELS[kind][1])
        sd = torch.load(model_file(kind), map_location='cpu')
        net.load_state_dict(sd.get('params_ema', sd))
        net.eval()
        _nets[kind] = net
    a = np.asarray(img.convert('RGB')).astype(np.float32) / 255
    with torch.no_grad():
        out = net(torch.from_numpy(a.transpose(2, 0, 1))[None]).clamp(0, 1)[0].numpy().transpose(1, 2, 0)
    return Image.fromarray((out * 255 + 0.5).astype(np.uint8), 'RGB')


def esrgan_rgba(img, kind='anime'):
    """4 times as large, with see-through parts: the colours with the see-through part filled from its neighbours
    (no dark halo), and the see-through edge made larger by the AI too, so that it is as sharp as the colours"""
    import cv2
    a = np.asarray(img.convert('RGBA')).astype(np.float32)
    solid = a[..., 3] > 0
    rgb = a[..., :3].copy()
    if (~solid).any() and solid.any():
        _, idx = cv2.distanceTransformWithLabels((~solid).astype(np.uint8), cv2.DIST_L2, 5, labelType=cv2.DIST_LABEL_PIXEL)
        ys, xs = np.nonzero(solid)
        lab = np.zeros(idx.max() + 1, np.int64)
        lab[idx[solid]] = np.arange(len(ys))
        near = lab[idx]
        rgb = rgb[ys[near], xs[near]]
    col = esrgan(Image.fromarray(rgb.astype(np.uint8), 'RGB'), kind)
    if solid.all():
        alpha = np.full((img.height * 4, img.width * 4), 255, np.float32)
    else:
        m = (solid * 255).astype(np.uint8)
        alpha = np.asarray(esrgan(Image.fromarray(np.dstack([m, m, m]), 'RGB'), kind)).astype(np.float32).mean(2)
        alpha = np.clip((alpha - 128) * 2 + 128, 0, 255)  # a little harder edge
    return Image.fromarray(np.dstack([np.asarray(col), alpha.astype(np.uint8)]), 'RGBA')


def hd8(img):
    """8 times as large (the riders' layer in port/video.c)"""
    return esrgan_rgba(img).resize((img.width * 8, img.height * 8), Image.LANCZOS)
