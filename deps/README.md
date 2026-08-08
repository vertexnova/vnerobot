# Dependencies

## Layout

- **external/** – Third-party (Google Test).
- **internal/** – VertexNova libraries (vnecommon, vnelogging, vnemath).

CMake modules live in **cmake/vnecmake**.

## Submodules

| Submodule | Path | URL |
|-----------|------|-----|
| vnecmake | `cmake/vnecmake` | https://github.com/vertexnova/vnecmake.git |
| googletest | `deps/external/googletest` | https://github.com/google/googletest.git |
| vnecommon | `deps/internal/vnecommon` | https://github.com/vertexnova/vnecommon.git |
| vnelogging | `deps/internal/vnelogging` | https://github.com/vertexnova/vnelogging.git |
| vnemath | `deps/internal/vnemath` | https://github.com/vertexnova/vnemath.git |

```bash
git submodule update --init --recursive
```

`vnemath` is **required**. CMake also falls back to sibling `../vnemath` if the submodule is missing.
