import { defineConfig } from 'vite'
import { dirname, resolve } from 'node:path'
import { fileURLToPath } from 'node:url'
import react from '@vitejs/plugin-react'

const __dirname = dirname(fileURLToPath(import.meta.url))

// https://vite.dev/config/
export default defineConfig({
  plugins: [react()],
  // where it's published. For another place, set UIX_WEB_BASE: "/" for the root of a site
  base: process.env.UIX_WEB_BASE ?? '/uix_web/',
  build: {
    rollupOptions: {
      input: {
        main: resolve(__dirname, 'index.html'),
        designer: resolve(__dirname, 'designer/index.html'),
        docs: resolve(__dirname, 'docs/index.html')
      },
    },
  },
})
