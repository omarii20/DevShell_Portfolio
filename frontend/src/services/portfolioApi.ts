import type {
    Project,
    ProjectsResponse,
    Profile,
    ProfileResponse
} from '../types/portfolio'

const API_BASE_URL = '/api/portfolio'

export async function getProjects(): Promise<Project[]>{
    const response = await fetch(`${API_BASE_URL}/projects`, {
        method: 'GET'
    })

    const data = await response.json()

    if (!response.ok || data?.success !== true){
        throw new Error(
            typeof data?.output === 'string'
                ? data.output
                : 'Failed to retrieve projects'
        )
    }

    if (!Array.isArray(data.projects)){
        throw new Error('Invalid projects response')
    }

    const result: ProjectsResponse = data

    return result.projects
}

export async function getProfile(): Promise<Profile>{
    const response = await fetch(`${API_BASE_URL}/profile`, {
        method: 'GET'
    })

    const data = await response.json()

    if (!response.ok || data?.success !== true){
        throw new Error(
            typeof data?.output === 'string'
                ? data.output
                : 'Failed to retrieve profile'
        )
    }

    const profile = data.profile

    if (!profile ||
        typeof profile.name !== 'string' ||
        typeof profile.title !== 'string' ||
        typeof profile.focus !== 'string' ||
        typeof profile.summary !== 'string'){
        throw new Error('Invalid profile response')
    }

    const result: ProfileResponse = data

    return result.profile
}