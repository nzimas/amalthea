"""Builds minimal Atelier patches for measurement: patch(units=[('GRMGen', {...})], mods=[('GRMAgitation', id, {...})]).
Parameters left out take the plug-in's defaults. A value may be (value, [(source_id, scale), ...]) to wire modulations."""
import sys
from xml.sax.saxutils import quoteattr


def _param(pid, v):
    if isinstance(v, tuple):
        val, wires = v
        inner = ''.join(f'<MODULATION source="{s}" scale="{sc}"/>' for s, sc in wires)
        return f'<PARAM id="{pid}" value="{val}" locked="0">{inner}</PARAM>'
    return f'<PARAM id="{pid}" value="{v}" locked="0"/>'


def patch(units, mods=(), in_gain=0.0, out_gain=0.0):
    m = ''.join(f'<{t} id="{i}">' + ''.join(_param(k, v) for k, v in p.items()) + f'<DATA id="name" value="m{i}"/></{t}>' for t, i, p in mods)
    u = ''.join(f'<{t}>' + ''.join(_param(k, v) for k, v in p.items()) + f'<PARAM id="bypass" value="0.0" locked="0"/><presets/></{t}>' for t, p in units)
    return ('<?xml version="1.0" encoding="UTF-8"?>\n<GRMTools version="1.0" minVersion="0.9">'
            f'<modulations>{m}</modulations><input>{_param("gain", in_gain)}</input><output>{_param("gain", out_gain)}</output>'
            f'<units>{u}</units><PARAM id="morph_time" value="0.0" locked="0"/></GRMTools>\n')


def write(path, units, mods=(), **kw):
    open(path, 'w').write(patch(units, mods, **kw))
