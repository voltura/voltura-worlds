# Rendering and resource choices

## Playback

The controller snapshots display assignments under the state mutex. The adapter workers own their GPU contexts and frame deadlines. PlaybackClock integrates motion and wind in double precision for each display. Christmas keeps a separate elapsed clock for its lighting and Tomte schedule and splits particle travel into coarse and fine components. Idle workers wait for a state change, a stop request or a fallback timeout. Active rendering still uses the compositor clock or a waitable timer.

Auto uses a display refresh divisor where possible, with a 24 FPS floor on displays that support it. Slow scenes prefer up to 30 FPS under automatic quality. The adapter evaluates GPU work every second after warmup. Three hot intervals above 30% measured rendering time or with frequent missed deadlines prompt a reduction. Fifteen cool intervals below 18% allow recovery. These thresholds guide scheduling. They do not measure total adapter utilization or guarantee power savings.

## Scene resources

The scene catalog keeps IPC names separate from persisted keys. The binding header names descriptor ranges and frame slots shared with HLSL. Geometry and emissive scenes retain floating-point scene targets. Three artwork Worlds use direct SDR composition and retain HDR paths. Static planetary skies stay in the existing scene target outside conservative globe bounds. Changing projection dimensions, brightness, palette, diagnostic mode or World invalidates that reuse.

The large maps are already block-compressed with complete mip chains. Retain the originals for high-resolution displays and an offline installation. In Eco, the material loader validates every DDS block range before uploading the suffix starting at 4096 pixels for 8K planetary maps. A small automatic Journey view also uses that suffix. A separate cache key prevents other displays from inheriting the lower-resolution map. Dropping the highest mip of an 8192 × 4096 BC7 or BC5 map saves 32 MiB of payload before allocation alignment. It does not reduce installer size.

## Development tools

The build, thumbnail, texture, media, packaging and signing scripts support production. Keep the texture builders for reproducibility and source attribution. Native capture and PIX tooling supports manual visual and GPU investigation. The smoke transport, density, pressure and cinematic studies are separate research paths. They are outside the ordinary application and release workflow. The fixed fine-density atlas now uses a single bounded page assignment in row-major order. It has no eviction or retirement lifecycle.
