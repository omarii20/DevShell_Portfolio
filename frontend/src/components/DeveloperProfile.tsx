import { useEffect, useState } from 'react'
import { Terminal } from 'lucide-react'
import { getProfile } from '../services/portfolioApi'
import type { Profile } from '../types/portfolio'

export default function DeveloperProfile(){

    const [profile, setProfile] = useState<Profile | null>(null)
    const [loading, setLoading] = useState(true)
    const [error, setError] = useState('')

    useEffect(() => {
        let isDisposed = false

        const loadProfile = async () => {
            try{
                const data = await getProfile()

                if (!isDisposed){
                    setProfile(data)
                }
            }
            catch{
                if (!isDisposed){
                    setError('Unable to load profile.')
                }
            }
            finally{
                if (!isDisposed){
                    setLoading(false)
                }
            }
        }

        void loadProfile()

        return () => {
            isDisposed = true
        }
    }, [])

    if (loading){
        return (
            <div className="p-6 text-sm text-text-secondary">
                Loading profile...
            </div>
        )
    }

    if (error || !profile){
        return (
            <div className="p-6 text-sm text-red-400">
                {error || 'Profile unavailable.'}
            </div>
        )
    }

    return (
        <div className="flex h-full flex-col gap-5 p-6">

            {/* Profile Icon */}
            <div className="flex h-14 w-14 items-center justify-center rounded-xl border border-primary/20 bg-primary/10">
                <Terminal className="h-8 w-8 text-primary" />
            </div>

            {/* Name & Title */}
            <div>
                <h2 className="text-2xl font-bold text-primary">
                    {profile.name}
                </h2>

                <p className="mt-2 text-sm text-text-secondary">
                    {profile.title}
                </p>
            </div>

            {/* Focus */}
            <div className="border-t border-border pt-4">
                <h3 className="mb-2 text-sm font-bold text-primary">
                    Focus
                </h3>

                <p className="text-sm leading-relaxed text-text-primary">
                    {profile.focus}
                </p>
            </div>

            {/* About Me */}
            <div>
                <h3 className="mb-2 text-sm font-bold text-primary">
                    About Me
                </h3>

                <p className="text-sm leading-relaxed text-text-secondary">
                    {profile.summary}
                </p>
            </div>

        </div>
    )
}