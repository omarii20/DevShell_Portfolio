import { Terminal } from 'lucide-react'

const technologies = [
    'C++',
    'Crow',
    'React',
    'TypeScript',
    'Tailwind CSS',
    'Docker'
]

export default function Footer(){

    const currentYear = new Date().getFullYear()

    return (
        <footer className="border-t border-border">

            <div className="mx-auto flex max-w-7xl flex-col gap-6 px-6 py-8 md:flex-row md:items-center md:justify-between">

                {/* Brand & Copyright */}
                <div>
                    <div className="flex items-center gap-2">

                        <Terminal className="h-5 w-5 text-primary" />

                        <span className="font-bold text-primary">
                            DevShell{' '}
                            <span className="text-text-primary">
                                Portfolio
                            </span>
                        </span>

                    </div>

                    <p className="mt-2 text-xs text-text-secondary">
                        © {currentYear} Mohamed Omari. All rights reserved.
                    </p>
                </div>

                {/* Technology Stack */}
                <div>
                    <p className="mb-2 text-xs text-text-secondary">
                        Built with
                    </p>

                    <div className="flex flex-wrap gap-2">

                        {technologies.map(technology => (
                            <span
                                key={technology}
                                className="rounded-md border border-border px-2 py-1 text-xs text-primary"
                            >
                                {technology}
                            </span>
                        ))}

                    </div>
                </div>

            </div>

        </footer>
    )
}