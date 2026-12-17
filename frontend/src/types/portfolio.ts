export interface ProjectRepository{
    name: string;
    url: string;
}

export interface Project{
    id: string;
    name: string;
    description: string;
    type?: string;
    icon?: string;
    featured: boolean;
    technologies: string[];
    repositories: ProjectRepository[];
    website_url: string | null;
}

export interface ProjectsResponse{
    success: true;
    projects: Project[];
}

export interface Profile{
    name: string;
    title: string;
    focus: string;
    summary: string;
}

export interface ProfileResponse{
    success: true;
    profile: Profile;
}