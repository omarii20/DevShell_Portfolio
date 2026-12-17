import { Code, Network, Truck, ExternalLink } from 'lucide-react'
import { FaGithub } from 'react-icons/fa'
import type { LucideIcon } from 'lucide-react'
import type { Project } from '../types/portfolio'

interface ProjectCardProps{
    project: Project;
}

const projectIcons: Record<string, LucideIcon> = {
    network: Network,
    truck: Truck,
    code: Code
}

export default function ProjectCard({ project }: ProjectCardProps){

    const ProjectIcon = projectIcons[project.icon ?? 'code'] ?? Code

    return (
        <article className="flex h-full flex-col gap-4 rounded-xl border border-border bg-surface p-6 transition-colors duration-300 hover:border-primary/60">

            {/* Project Icon & Type */}
            <div className="flex items-center justify-between gap-3">

                <div className="flex h-12 w-12 items-center justify-center rounded-lg bg-primary/10">
                    <ProjectIcon className="h-6 w-6 text-primary" />
                </div>

                {project.type && (
                    <span className="text-xs text-text-secondary">
                        {project.type}
                    </span>
                )}

            </div>

            {/* Project Name */}
            <h3 className="text-lg font-bold text-primary">
                {project.name}
            </h3>

            {/* Project Description */}
            <p className="text-sm leading-relaxed text-text-secondary">
                {project.description}
            </p>

            {/* Technologies */}
            <div className="flex flex-wrap gap-2">

                {project.technologies.map((technology) => (
                    <span
                        key={technology}
                        className="rounded-md border border-primary/20 bg-primary/5 px-2 py-1 text-xs text-primary"
                    >
                        {technology}
                    </span>
                ))}

            </div>

            {/* Repository & Website Links */}
            <div className="mt-auto flex flex-wrap items-center gap-4 border-t border-border pt-4">

                {project.repositories.map((repository) => (
                    <a
                        key={repository.url}
                        href={repository.url}
                        target="_blank"
                        rel="noopener noreferrer"
                        className="flex items-center gap-2 text-xs text-text-secondary transition-colors hover:text-primary"
                    >
                        <FaGithub className="h-4 w-4" />
                        {repository.name}
                    </a>
                ))}

                {project.website_url && (
                    <a
                        href={project.website_url}
                        target="_blank"
                        rel="noopener noreferrer"
                        className="flex items-center gap-2 text-xs text-text-secondary transition-colors hover:text-primary"
                    >
                        <ExternalLink className="h-4 w-4" />
                        Live Website
                    </a>
                )}

            </div>

        </article>
    )
}