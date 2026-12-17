import { TerminalColors, colorize } from './terminalColors'
import type { CommandInfo } from '../types/terminal'

export function formatOutput(output: string, success: boolean, command: string): string{

    if (!success || isCommandError(output)){
        return colorize(output, TerminalColors.red)
    }

    if (output.startsWith('Usage:')){
        return colorize(output, TerminalColors.yellow)
    }

    const commandName = command.trim().split(/\s+/)[0]

    let formattedOutput = output

    if (commandName === 'skills'){
        formattedOutput = formatSkills(formattedOutput)
    }

    const headingCommands = [
        'projects',
        'experience',
        'education',
        'certifications'
    ]

    if (headingCommands.includes(commandName)){
        formattedOutput = formatHeadings(formattedOutput)
    }

    if (commandName === 'neofetch'){
        formattedOutput = formatNeofetch(formattedOutput)
    }

    if (commandName === 'resume'){
        formattedOutput = formatResume(formattedOutput)
    }

    if (commandName === 'help' || commandName === 'neofetch'){
        formattedOutput = formatCommandNames(formattedOutput)
    }

    formattedOutput = formatLabels(formattedOutput)
    formattedOutput = formatUrls(formattedOutput)

    return formattedOutput
}

function formatUrls(output: string): string{
    const urlRegex = /https?:\/\/[^\s]+/g

    return output.replace(urlRegex, (url) => {
        return colorize(url, TerminalColors.cyan)
    })
}

function formatSkills(output: string): string{
    const skillsRegex = /^([a-z_]+:)(\r?\n(?:[ \t]+-[ \t]+[^\r\n]+(?:\r?\n|$))+)/gm

    return output.replace(skillsRegex, (_, category, technologies) => {
        return colorize(category, TerminalColors.green) + technologies
    })
}

function isCommandError(output: string): boolean{
    const errorPrefixes = [
        'Command not found:',
        'Project not found:',
        'Unknown skill category:',
        'Experience not found:',
    ]

    return errorPrefixes.some((prefix) => {
        return output.startsWith(prefix)
    })
}

function formatLabels(output: string): string{
    const labelsRegex = /^([ \t]*)(ID:|Type:|Featured:|Technologies:|Repositories:|Website:|Responsibilities:|Company:|Period:|Source Code:|Backend:|Frontend:|Institution:|Status:|Duration:|GPA:|Resume:|Download:|Email:|Phone:|GitHub:|LinkedIn:)/gm

    return output.replace(labelsRegex, (_, spacing, label) => {
        return spacing + colorize(label, TerminalColors.gray)
    })
}

function formatHeadings(output: string): string{
    const headingsRegex = /^(?![ \t]|(?:ID|Company|Period|Institution|Status|Duration|Type|Featured|GPA):)([^\r\n]+)(?=\r?\n(?:ID:|Company:|Period:|Institution:|Status:|Duration:))/gm

    return output.replace(headingsRegex, (heading) => {
        return colorize(heading, TerminalColors.green)
    })
}

function formatNeofetch(output: string): string{
    const logoRegex = /^([^\r\n]*?)(?=(?:Name|Role|Focus|Programming|Projects|Shell):)/gm

    return output.replace(logoRegex, (logo) => {
        return colorize(logo, TerminalColors.green)
    })
}

function formatResume(output: string): string{
    const resumeRegex = /^(Download:[ \t]*)(\/resume\.pdf)$/gm

    return output.replace(resumeRegex, (_, label, path) => {
        const url = new URL(path, window.location.origin).href

        return label + url
    })
}

export function formatCommandList(commands: CommandInfo[]): string{
    if (commands.length === 0){
        return ''
    }

    const maxWidth = Math.max(...commands.map(command => command.name.length))

    return commands.map(command => {
        return `${command.name.padEnd(maxWidth)} - ${command.description}`
    }).join('\n')
}

function formatCommandNames(output: string): string{
    const commandRegex = /^([ \t]*)([a-z][a-z0-9_-]*)([ \t]+)(-)([ \t]+)/gm

    return output.replace(commandRegex, (_, indent, name, spacing, separator, trailingSpace) => {
        return indent +
               colorize(name, TerminalColors.green) +
               spacing +
               colorize(separator, TerminalColors.gray) +
               trailingSpace
    })
}