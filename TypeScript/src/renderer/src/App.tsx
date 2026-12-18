import React, { useState, useCallback } from 'react'
import SerialPortSection from './components/SerialPortSection'
import TCPSection from './components/TCPSection'
import MessageSection from './components/MessageSection'
import LogSection from './components/LogSection'

type TabId = 'serial' | 'tcp'

const TABS: { id: TabId; label: string }[] = [
  { id: 'serial', label: 'Serial' },
  { id: 'tcp', label: 'TCP' },
]

export default function App(): React.JSX.Element {
  const [activeTab, setActiveTab] = useState<TabId>('serial')
  const [isConnectedStatus, setIsConnectedStatus] = useState<boolean>(false)
  const [receivedMessage, setReceivedMessage] = useState<string>('')
  const [decodeMode, setDecodeModeState] = useState<'yes' | 'no'>('yes')
  const [sendMode, setSendModeState] = useState<'text' | 'hex'>('text')

  const appendLog = useCallback((message: string): void => {
    setReceivedMessage((prev) => prev + message + '\n')
  }, [])

  const clearLog = useCallback((): void => {
    setReceivedMessage('')
  }, [])

  return (
    <main className="min-h-screen bg-slate-100 p-6 text-slate-800">
      <div className="mx-auto flex w-full max-w-3xl flex-col gap-6">
        <header>
          <h1 className="text-2xl font-bold">COMTool</h1>
          <p className="text-sm text-slate-500">
            {activeTab === 'serial' ? 'Serial communication' : 'TCP communication'}
          </p>
        </header>
        <div role="tablist" className="flex gap-1 border-b border-slate-300">
          {TABS.map((tab) => {
            const isActive = tab.id === activeTab
            return (
              <button
                key={tab.id}
                id={`tab-${tab.id}`}
                type="button"
                role="tab"
                aria-selected={isActive}
                aria-controls={`panel-${tab.id}`}
                disabled={isConnectedStatus}
                onClick={() => setActiveTab(tab.id)}
                className={`-mb-px rounded-t-lg border border-b-0 px-5 py-2 text-sm font-medium transition-colors focus:outline-none focus-visible:ring-2 focus-visible:ring-blue-300 ${
                  isActive
                    ? 'border-slate-300 bg-white text-blue-600'
                    : 'border-transparent text-slate-500 hover:bg-slate-200 hover:text-slate-700'
                } disabled:cursor-not-allowed disabled:opacity-50`}
              >
                {tab.label}
              </button>
            )
          })}
        </div>
        <div id={`panel-${activeTab}`} role="tabpanel" aria-labelledby={`tab-${activeTab}`}>
          {activeTab === 'serial' && (
            <SerialPortSection
              setIsConnected={setIsConnectedStatus}
              isConnectedStatus={isConnectedStatus}
              appendLog={appendLog}
            />
          )}
          {activeTab === 'tcp' && (
            <TCPSection
              setIsConnected={setIsConnectedStatus}
              isConnectedStatus={isConnectedStatus}
              appendLog={appendLog}
            />
          )}
        </div>
        <MessageSection
          isConnectedStatus={isConnectedStatus}
          appendLog={appendLog}
          sendMode={sendMode}
        />
        <LogSection
          isConnectedStatus={isConnectedStatus}
          receivedMessage={receivedMessage}
          setDecodeMode={setDecodeModeState}
          setSendMode={setSendModeState}
          appendLog={appendLog}
          clearLog={clearLog}
          sendMode={sendMode}
          decodeMode={decodeMode}
        />
      </div>
    </main>
  )
}
