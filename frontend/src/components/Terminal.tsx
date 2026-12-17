import { useEffect, useRef } from 'react'
import { Terminal as XTerm } from '@xterm/xterm'
import { FitAddon } from '@xterm/addon-fit'
import { WebLinksAddon } from '@xterm/addon-web-links'
import '@xterm/xterm/css/xterm.css'
import { executeCommand, getAvailableCommands } from '../services/terminalApi'
import { TerminalColors, TerminalTheme, colorize } from '../utils/terminalColors'
import { formatOutput, formatCommandList } from '../utils/terminalFormatter'

export default function Terminal() {

  const terminalRef = useRef<HTMLDivElement>(null)

  useEffect(() => {

    if (!terminalRef.current) return

    const terminal = new XTerm({
        cursorBlink: true,
        cursorStyle: 'block',
        fontSize: 14,
        fontFamily: 'monospace',
        theme: TerminalTheme,
    })

    const fitAddon = new FitAddon()
    const webLinksAddon = new WebLinksAddon()

    terminal.loadAddon(fitAddon)
    terminal.loadAddon(webLinksAddon)

    terminal.open(terminalRef.current)

    fitAddon.fit()

    terminal.writeln(colorize('Welcome to DevShell v1.0', TerminalColors.green))
    terminal.writeln('')
    terminal.writeln('Explore my portfolio using terminal commands.')
    terminal.writeln('')
    terminal.writeln(
        `Type ${colorize('help', TerminalColors.green)} to view available commands.`
    )
    terminal.writeln(
        `Type ${colorize('clear', TerminalColors.green)} to clear the terminal.`
    )
    terminal.writeln('')
    terminal.write(colorize('devshell:~$ ', TerminalColors.green))

    let inputBuffer = ''
    let isExecuting = false
    let isDisposed = false

    const handleCommand = async (command: string) => {
      isExecuting = true

      try {
            if (command === 'help'){
                const commands = await getAvailableCommands()

                if (isDisposed) return

                const output = formatCommandList(commands)
                const formattedOutput = formatOutput(output, true, command)

                terminal.writeln(formattedOutput.replace(/\r?\n/g, '\r\n'))

                return
            }

          const response = await executeCommand(command)

          if (isDisposed) return

          const output = formatOutput(response.output, response.success, command)

          terminal.writeln(output.replace(/\r?\n/g, '\r\n'))
      }
      catch {
          if (isDisposed) return

          terminal.writeln(
              colorize('Unable to communicate with the server.', TerminalColors.red)
          )      
      }
      finally {
          isExecuting = false

          if (!isDisposed) {
              terminal.write(colorize('devshell:~$ ', TerminalColors.green))
          }
      }
  }

    const inputListener = terminal.onData((data) => {
        if(isExecuting || isDisposed) return

        // Handle Ctrl+C
        if (data === '\x03'){
            inputBuffer = ''

            terminal.write('^C\r\n')
            terminal.write(colorize('devshell:~$ ', TerminalColors.green))

            return
        }

        // Handle Enter
        if(data === '\r') {
            const command = inputBuffer.trim()

            terminal.write('\r\n')

            inputBuffer = ''

            // Handle empty input locally
            if (command.length === 0) {
                terminal.write(colorize('devshell:~$ ', TerminalColors.green))
                return
            }

            // Handle clear command locally
            if (command === 'clear'){
                terminal.clear()
                terminal.write(colorize('devshell:~$ ', TerminalColors.green))
                return
            }

            // Execute command through the C++ backend
            void handleCommand(command)

          return
        }

        // Handle Backspace
        if(data === '\x7f' || data === '\b') {
            if(inputBuffer.length > 0) {
                inputBuffer = inputBuffer.slice(0, -1)
                terminal.write('\b \b')
            }
            return
        }

        // Handle printable characters
        if (/^[\x20-\x7E]+$/.test(data)) {
            inputBuffer += data
            terminal.write(data)
        }
    })

    const resizeObserver = new ResizeObserver(() => {
      fitAddon.fit()
    })

    resizeObserver.observe(terminalRef.current)

    return () => {
      isDisposed = true
      inputListener.dispose()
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