import type { ElectronAPI } from '@electron-toolkit/preload'
import type ComAPI from '../shared/ComAPI'

declare global {
  interface Window {
    electron: ElectronAPI
    api: unknown
    comApi: ComAPI
  }
}
