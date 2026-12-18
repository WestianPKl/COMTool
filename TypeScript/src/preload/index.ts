import { contextBridge, ipcRenderer } from 'electron'
import { electronAPI } from '@electron-toolkit/preload'
import type ComAPI from '../shared/ComAPI'

const comAPI: ComAPI = {
  connectSerial: (port, baudRate, timeout) =>
    ipcRenderer.invoke('comApi:connectSerial', port, baudRate, timeout),
  connectTcp: (ip, port, timeout) => ipcRenderer.invoke('comApi:connectTcp', ip, port, timeout),
  disconnect: () => ipcRenderer.invoke('comApi:disconnect'),
  isConnected: () => ipcRenderer.invoke('comApi:isConnected'),
  getLastError: () => ipcRenderer.invoke('comApi:getLastError'),
  send: (data) => ipcRenderer.invoke('comApi:send', data),
  receive: (maxLength) => ipcRenderer.invoke('comApi:receive', maxLength),
  listPorts: () => ipcRenderer.invoke('comApi:listPorts'),
  saveLog: (content, defaultName) => ipcRenderer.invoke('comApi:saveLog', content, defaultName),

  onReceive: (callback) => {
    const listener = (_event: Electron.IpcRendererEvent, data: Uint8Array): void => {
      callback(data)
    }

    ipcRenderer.on('comApi:received', listener)

    return () => {
      ipcRenderer.removeListener('comApi:received', listener)
    }
  },
}

const api = {}

if (process.contextIsolated) {
  try {
    contextBridge.exposeInMainWorld('electron', electronAPI)
    contextBridge.exposeInMainWorld('api', api)
    contextBridge.exposeInMainWorld('comApi', comAPI)
  } catch (error) {
    console.error(error)
  }
}
