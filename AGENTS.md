# AGENTS.md

## Cursor Cloud specific instructions

VietQR Generator is a **frontend-only** Vite + React 19 + TypeScript app (no backend, no database, no env vars). Standard commands live in `README.md` and `package.json`.

- Dev server: `npm run dev` (Vite, serves on port `5173`). Use `-- --host` to bind externally if needed.
- Type-check + production build: `npm run build` (`tsc -b && vite build`).
- There is **no lint script and no ESLint config** in this repo; type-checking via `npm run build` is the only static check.
- The app calls external VietQR APIs directly from the browser with **no offline fallback**: `api.vietqr.io/v2/banks` populates the bank dropdown, and `img.vietqr.io` renders the QR image. Outbound internet to `*.vietqr.io` must be reachable for the core flow (bank list + QR rendering) to work end-to-end; no API keys are required.
