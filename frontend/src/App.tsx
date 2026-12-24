import Header from './components/Header'
import HeroSection from './components/HeroSection'
import FeaturedProjects from './components/FeaturedProjects'
import Footer from './components/Footer'
import { Analytics } from "@vercel/analytics/react";

function App(){
    return (
        <div className="flex min-h-screen flex-col bg-background">

            <Header />

            <main className="flex-1">
                <HeroSection />
                <FeaturedProjects />
            </main>

            <Footer />
            <Analytics />

        </div>
    )
}

export default App