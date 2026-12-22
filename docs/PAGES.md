# Product website

`site/` is the standalone public product site, separate from the native app and developer documentation. It is plain HTML, CSS and JavaScript with local imagery and H.264 clips. No build or package installation is needed.

## Preview

```powershell
python -m http.server 8080 --bind 127.0.0.1 --directory site
```

Visit `http://127.0.0.1:8080`. Stop the server with Ctrl+C when finished. Verify all 27 scene choices, play/pause, fullscreen, narrow layouts, keyboard focus and reduced-motion behavior. Motion stays enabled unless the visitor pauses it.

## Native media

The gallery's silent, eight-second clips are captured directly by the app's native renderer at 30 frames per second. The standard capture is 1600 × 900. Swedish Christmas is 1280 × 720. They use ordinary scene settings, without capture-only visual experiments, interpolation or retiming. They show actual native graphics; they do not verify physical desktop attachment. Only the selected clip plays; it pauses when hidden or out of view. Posters remain available when video playback is blocked. The 1200 × 630 social preview is composed from these same native posters and features Earth beside native thumbnails of the other ten Solar System Worlds.

To regenerate after building the app, install the development tools with `python -m pip install -r requirements-dev.txt` (the script also supports `.deps/python`) and run:

```powershell
python scripts/capture-site-media.py
```

To refresh the eleven Solar System Worlds while retaining the other recordings:

```powershell
python scripts/capture-site-media.py --scenes mercury venus earth mars jupiter saturn uranus neptune moon pluto sun
```

Solar System Journey records eight seconds of the approach to Uranus at normal speed, including arrival. Its poster shows Uranus and its rings at the stop.

The social preview is regenerated after capture. To regenerate only that preview from existing native posters, use `--social-only`.

Intermediate frames and metrics use a temporary folder in `artifacts/` that is removed after each scene. Encoded MP4s and JPEG posters live in `site/assets/`. Artwork credits follow [THIRD-PARTY-NOTICES.md](../THIRD-PARTY-NOTICES.md) and the linked asset notices.

## Publish

Source and website content live on `main`. The `.github/workflows/pages.yml` workflow publishes `site/` to GitHub Pages when the site or workflow changes on `main`, or when manually dispatched.

After publishing the signed release and committing its site links:

```powershell
git push origin main
```

GitHub Pages uses GitHub Actions as its publishing source. The `github-pages` environment allows deployments from `main`. `site/.nojekyll` keeps the static files unchanged. Only the website is uploaded; application binaries are distributed through Releases.

In Actions, find the **Publish website** run for the commit you pushed and wait for **Deploy website** to succeed before checking the live site.

If a run fails, read the failed step first with `gh run view <run-id> --log-failed`. GitHub can finish the upload before its artifact lookup lists the file. The workflow waits for the uploaded artifact ID to appear, and each attempt uses a unique artifact name. For a failure on a commit that predates those changes, dispatch a fresh run from current `main` with `gh workflow run pages.yml --ref main`. Rerunning the old commit can leave two artifacts named `github-pages` and block deployment.

## Domain

- Public URL: `https://worlds.voltura.se/`
- `site/CNAME`: `worlds.voltura.se`
- one.com DNS: CNAME host `worlds`, target `voltura.github.io`, default TTL.
- GitHub Pages custom domain: `worlds.voltura.se`; enforce HTTPS after certificate provisioning.

Preserve unrelated DNS records. Following publication, verify the canonical domain, valid HTTPS, page content, CSS, posters and clips. A successful Pages build alone does not prove DNS propagation or certificate readiness.

## Downloads

The two Download for Windows buttons point to the matching installer under `voltura/voltura-worlds/releases/download/v<version>/`. Publish the signed installer before pushing site links. Update both buttons, the preview version label, README and user guide together. Check the published download links and changed site content after Pages finishes.

Feature descriptions must distinguish the downloadable installer from current development features. Keep the development section clearly labeled until a release containing those capabilities is published.
