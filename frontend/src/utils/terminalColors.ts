export const TerminalColors = {
    reset: '\x1b[0m',
    green: '\x1b[32m',
    red: '\x1b[31m',
    yellow: '\x1b[33m',
    cyan: '\x1b[36m',
    white: '\x1b[37m',
    gray: '\x1b[90m',
} as const;

export const TerminalTheme = {
    background: '#0d151c',
    foreground: '#e2e8f0',
    cursor: '#4ade80',
    green: '#4ade80',
    red: '#f87171',
    yellow: '#facc15',
    cyan: '#22d3ee',
    white: '#e2e8f0',
    brightBlack: '#94a3b8',
} as const;

export function colorize(text: string, color: string): string{
    return `${color}${text}${TerminalColors.reset}`;
}

