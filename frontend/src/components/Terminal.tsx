import { useEffect, useRef } from 'react'
import { Terminal as XTerm } from '@xterm/xterm'
import { FitAddon } from '@xterm/addon-fit'

import '@xterm/xterm/css/xterm.css'

export default function Terminal() {

  const terminalRef = useRef<HTMLDivElement>(null)

  useEffect(() => {

    if (!terminalRef.current) return

    const terminal = new XTerm({
      cursorBlink: true,
      cursorStyle: 'block',
      fontSize: 14,
      fontFamily: 'monospace',

      theme: {
        background: '#0d151c',
        foreground: '#e2e8f0',
        cursor: '#4ade80',
        green: '#4ade80',
      },
    })

    const fitAddon = new FitAddon()

    terminal.loadAddon(fitAddon)
    terminal.open(terminalRef.current)

    fitAddon.fit()

    terminal.writeln('\x1b[32mWelcome to DevShell v1.0\x1b[0m')
    terminal.writeln('')
    terminal.writeln('Explore my portfolio using terminal commands.')
    terminal.writeln('')

    terminal.write('\x1b[32mdevshell:~$ \x1b[0m')

    const resizeObserver = new ResizeObserver(() => {
      fitAddon.fit()
    })

    resizeObserver.observe(terminalRef.current)

    return () => {
      resizeObserver.disconnect()
      terminal.dispose()
    }

  }, [])

  return (
    <div className="min-w-0 p-6">
      <div
        ref={terminalRef}
        className="w-full h-[400px]"
      />
    </div>
  )
}