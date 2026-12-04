#!/usr/bin/env python3
"""Build indexed vertices and triangles from the original TinyGL gear parameters."""
from pathlib import Path
import math
import struct

OUT = Path(__file__).resolve().parents[1]/'user/gears/mesh.bin'


def mesh(inner, outer, width, teeth):
    vertices = {}
    triangles = []
    step = 2*math.pi/teeth
    r1, r2 = outer-0.35, outer+0.35

    def point(radius, theta, side):
        return (radius*math.cos(theta), radius*math.sin(theta), side*width/2)

    def face(points, normals):
        idx = []
        for pos, normal in zip(points, normals):
            vertex = struct.pack('<6f', *pos, *normal)
            idx.append(vertices.setdefault(vertex, len(vertices)))
        for i in range(1, len(idx)-1):
            triangles.append((idx[0], idx[i], idx[i+1]))

    for tooth in range(teeth):
        a = step*tooth
        outline = [(r1, a), (r2, a+step/4), (r2, a+step/2), (r1, a+3*step/4), (r1, a+step)]
        for side in (1,-1):
            xy = [[(inner,a), outline[0], outline[3]],
                  [(inner,a), outline[3], outline[4], (inner,a+step)],
                  outline[:4]]
            for polygon in xy:
                points = [point(radius, theta, side) for radius, theta in polygon]
                if side == -1:
                    points.reverse()
                face(points, [(0,0,side)]*len(points))
        for i in range(4):
            p,q = outline[i:i+2]
            x0,y0,_ = point(*p,1)
            x1,y1,_ = point(*q,1)
            if i in (1,3):
                normal = (math.cos(a),math.sin(a),0)
            else:
                size = math.hypot(x1-x0,y1-y0)
                normal = ((y1-y0)/size,(x0-x1)/size,0)
            face([point(*p,1),point(*p,-1),point(*q,-1),point(*q,1)], [normal]*4)
        # TinyGL smooth-shades the inner cylinder.
        points = [point(inner,a,-1),point(inner,a,1),point(inner,a+step,1),point(inner,a+step,-1)]
        normals = [(-math.cos(t),-math.sin(t),0) for t in (a,a,a+step,a+step)]
        face(points,normals)
    raw = b''.join(vertices) + b''.join(struct.pack('<HHH',*t) for t in triangles)
    return len(vertices),len(triangles),raw


def main():
    raw = bytearray()
    for params in ((1,4,1,20),(.5,2,2,10),(1.3,2,.5,10)):
        count, faces, data = mesh(*params)
        assert count <= 1024
        raw.extend(struct.pack('<II',count,faces) + data)
    OUT.write_bytes(raw)


if __name__=='__main__':
    main()
