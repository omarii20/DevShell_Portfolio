import { useEffect, useState } from 'react'
import { FolderCode, ArrowRight } from 'lucide-react'
import ProjectCard from './ProjectCard'
import { getProjects } from '../services/portfolioApi'
import type { Project } from '../types/portfolio'

export default function FeaturedProjects(){

    const [projects, setProjects] = useState<Project[]>([])
    const [loading, setLoading] = useState(true)
    const [error, setError] = useState('')
    const [showAll, setShowAll] = useState(false)

    useEffect(() => {
        let isDisposed = false

        const loadProjects = async () => {
            try{
                const data = await getProjects()

                if (!isDisposed){
                    setProjects(data)
                }
            }
            catch{
                if (!isDisposed){
                    setError('Unable to load projects.')
                }
            }
            finally{
                if (!isDisposed){
                    setLoading(false)
                }
            }
        }

        void loadProjects()

        return () => {
            isDisposed = true
        }
    }, [])

    const visibleProjects = showAll
        ? projects
        : projects.filter(project => project.featured)

    return (
        <section className="mx-auto max-w-7xl px-6 pb-12">

            {/* Section Header */}
            <div className="mb-6">
                <div className="flex items-center gap-3">
                    <FolderCode className="h-6 w-6 text-primary" />

                    <h2 className="text-2xl font-bold text-text-primary">
                        {showAll ? 'All Projects' : 'Featured Projects'}
                    </h2>
                </div>

                <p className="mt-2 text-sm text-text-secondary">
                    A selection of my software engineering projects.
                </p>
            </div>

            {/* Loading State */}
            {loading && (
                <p className="text-sm text-text-secondary">
                    Loading projects...
                </p>
            )}

            {/* Error State */}
            {error && (
                <p className="text-sm text-red-400">
                    {error}
                </p>
            )}

            {/* Projects Grid */}
            {!loading && !error && (
                <div className="grid grid-cols-1 gap-6 md:grid-cols-2 lg:grid-cols-3">

                    {visibleProjects.map(project => (
                        <ProjectCard
                            key={project.id}
                            project={project}
                        />
                    ))}

                </div>
            )}

            {/* View All Projects */}
            {!loading && !error && projects.some(project => !project.featured) && (
                <div className="mt-8 flex justify-center">

                    <button
                        type="button"
                        onClick={() => setShowAll(previous => !previous)}
                        className="flex cursor-pointer items-center gap-2 rounded-lg border border-primary/40 px-5 py-3 text-sm text-primary transition-colors hover:bg-primary/10"
                    >
                        {showAll ? 'Show Featured Projects' : 'View All Projects'}

                        <ArrowRight className="h-4 w-4" />
                    </button>

                </div>
            )}

        </section>
    )
}