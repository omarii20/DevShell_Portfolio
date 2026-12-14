export interface CommandInfo{
    name: string;
    description: string;
}

export interface ExecuteCommandRequest{
    command: string;
}

export interface ExecuteCommandResponse{
    success: boolean;
    output: string;
}

export interface AvailableCommandsResponse{
    success: true;
    commands: CommandInfo[];
}