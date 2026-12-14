import type {
    ExecuteCommandRequest,
    ExecuteCommandResponse,
    AvailableCommandsResponse,
    CommandInfo
} from '../types/terminal';

const API_BASE_URL = '/api/terminal';

// Execute a terminal command
export async function executeCommand(command: string): Promise<ExecuteCommandResponse>{
    const request: ExecuteCommandRequest = { command };

    const response = await fetch(`${API_BASE_URL}/execute`, {
        method: 'POST',
        headers: {
            'Content-Type': 'application/json'
        },
        body: JSON.stringify(request)
    });

    const data = await response.json();

    // Validate response structure and data types
    if (!data || typeof data.success !== 'boolean' || typeof data.output !== 'string'){
        throw new Error('Invalid server response');
    }

    return data;
}

// Retrieve all available terminal commands
export async function getAvailableCommands(): Promise<CommandInfo[]>{
    const response = await fetch(`${API_BASE_URL}/commands`, {
        method: 'GET'
    });

    const data = await response.json();

    // Handle unsuccessful HTTP responses
    if (!response.ok || data?.success !== true){
        throw new Error(
            typeof data?.output === 'string'
                ? data.output
                : 'Failed to retrieve available commands'
        );
    }

    // Validate commands array
    if (!Array.isArray(data.commands)){
        throw new Error('Invalid commands response');
    }

    // Validate each command object
    for (const command of data.commands){
        if (
            !command ||
            typeof command.name !== 'string' ||
            typeof command.description !== 'string'
        ){
            throw new Error('Invalid command information');
        }
    }

    const result: AvailableCommandsResponse = data;

    return result.commands;
}